#!/bin/sh
set -eu

# Run from the repository root, including a-Shell's picked folder.
cd "$(dirname "$0")"
ROOT="$(pwd)"
BUILD="$ROOT/build/shell"
DEPS="$BUILD/deps"
CC=${CC:-clang}
CXX=${CXX:-clang++}

mkdir -p "$DEPS" "$BUILD/obj"
TARGET="$("$CXX" -dumpmachine)"
echo "RASTA - $TARGET"

case "$TARGET" in
    *wasm*)
        BINARY="$BUILD/tests.wasm"
        GTEST_FLAGS="-DGTEST_HAS_PTHREAD=0 -DGTEST_HAS_STREAM_REDIRECTION=0 -DGTEST_HAS_POSIX_RE=0 -DGTEST_HAS_FILE_SYSTEM=0 -fno-exceptions -D_WASI_EMULATED_SIGNAL"
        LINK_FLAGS="-lwasi-emulated-signal"
        COMPILE_FLAGS="-Wno-unused-command-line-argument"
        ;;
    *)
        BINARY="$BUILD/tests"
        GTEST_FLAGS="-DGTEST_HAS_PTHREAD=0"
        LINK_FLAGS=""
        COMPILE_FLAGS=""
        ;;
esac

fetch()
{
    name="$1"
    url="$2"
    if [ ! -f "$DEPS/$name/.ready" ]; then
        echo "Downloading $name"
        curl -fL --retry 2 "$url" -o "$DEPS/$name.tar.gz"
        if ! tar -xzf "$DEPS/$name.tar.gz" -C "$DEPS"; then
            python3 -m tarfile -e "$DEPS/$name.tar.gz" "$DEPS"
        fi
        touch "$DEPS/$name/.ready"
        rm -f "$DEPS/$name.tar.gz"
    else
        echo "Using cached $name"
    fi
}

fetch zlib-1.3.1 https://github.com/madler/zlib/archive/refs/tags/v1.3.1.tar.gz
fetch libpng-1.6.59 https://github.com/pnggroup/libpng/archive/refs/tags/v1.6.59.tar.gz
fetch googletest-1.17.0 https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz

Z="$DEPS/zlib-1.3.1"
P="$DEPS/libpng-1.6.59"
G="$DEPS/googletest-1.17.0/googletest"

# Separate object directories prevent basename collisions and stale objects
# from the previous build script from entering the linker.
OBJ="$BUILD/obj/$TARGET"
mkdir -p "$OBJ/zlib" "$OBJ/png" "$OBJ/gtest" "$OBJ/rasta" "$OBJ/test"

Z_SOURCES="adler32 compress crc32 deflate infback inffast inflate inftrees trees uncompr zutil"
P_SOURCES="png pngerror pngget pngmem pngpread pngread pngrio pngrtran pngrutil pngset pngtrans pngwio pngwrite pngwtran pngwutil"
G_SOURCES="gtest-assertion-result gtest-death-test gtest-filepath gtest-matchers gtest-port gtest-printers gtest-test-part gtest-typed-test gtest gtest_main"

cd "$ROOT"
set -- $Z_SOURCES $P_SOURCES $G_SOURCES src/*.cpp test/*/*.cpp test/*.cpp
TOTAL=$#
STEP=0
set --

# Reuse successful compilations. Rebuild when this script, the source,
# or a project header changes. Downloaded dependencies are pinned.
compile()
{
    object="$1"
    source="$2"
    shift 2
    STEP=$((STEP + 1))
    rebuild=0
    if [ ! -f "$object" ] || [ "$source" -nt "$object" ] ||
       [ "$ROOT/build.sh" -nt "$object" ]; then
        rebuild=1
    fi
    case "$source" in
        "$ROOT"/src/*|"$ROOT"/test/*)
            for header in "$ROOT"/include/*.h "$ROOT"/test/*.h; do
                if [ "$header" -nt "$object" ]; then rebuild=1; fi
            done
            ;;
    esac
    if [ "$rebuild" -eq 0 ]; then
        printf '[%3d/%3d] CACHED %s\n' "$STEP" "$TOTAL" "${source#"$ROOT/"}"
        return
    fi
    printf '[%3d/%3d] CC     %s\n' "$STEP" "$TOTAL" "${source#"$ROOT/"}"
    # Compile into a temporary object: an interrupted build cannot cache
    # a partially written object file.
    "$@" -c "$source" -o "$object.tmp"
    mv "$object.tmp" "$object"
}

echo "Building zlib + libpng"
if [ ! -f "$P/pnglibconf.h" ]; then
    cp "$P/scripts/pnglibconf.h.prebuilt" "$P/pnglibconf.h"
fi
for name in $Z_SOURCES; do
    compile "$OBJ/zlib/$name.o" "$Z/$name.c" "$CC" -O2 $COMPILE_FLAGS -DZ_SOLO -I"$Z"
    set -- "$@" "$OBJ/zlib/$name.o"
done
for name in $P_SOURCES; do
    compile "$OBJ/png/$name.o" "$P/$name.c" "$CC" -O2 $COMPILE_FLAGS -DZ_SOLO -I"$Z" -I"$P"
    set -- "$@" "$OBJ/png/$name.o"
done

echo "Building RASTA (C++11, -O3)"
for file in src/*.cpp; do
    output="$OBJ/rasta/${file##*/}.o"
    compile "$output" "$ROOT/$file" "$CXX" -O3 -std=c++11 $COMPILE_FLAGS -I"$ROOT/include"
    set -- "$@" "$output"
done

echo "Building GoogleTest (C++17, -O0)"
# Compile individual translation units rather than gtest-all.cc.
# Only the test framework is unoptimized, not RASTA or the benchmark code.
for name in $G_SOURCES; do
    compile "$OBJ/gtest/$name.o" "$G/src/$name.cc" "$CXX" -O0 -std=c++17 \
        $COMPILE_FLAGS $GTEST_FLAGS -I"$G" -I"$G/include"
    set -- "$@" "$OBJ/gtest/$name.o"
done

echo "Building tests (C++17, -O3)"
for file in test/*/*.cpp test/*.cpp; do
    output="$OBJ/$file.o"
    mkdir -p "$(dirname "$output")"
    compile "$output" "$ROOT/$file" "$CXX" -O3 -std=c++17 \
        $COMPILE_FLAGS $GTEST_FLAGS -I"$ROOT/include" -I"$ROOT/test" \
        -I"$G/include" -I"$P" -I"$Z"
    set -- "$@" "$output"
done

echo "Linking $BINARY"
"$CXX" "$@" $LINK_FLAGS -o "$BINARY"
echo "Build complete"

run_tests()
{
    case "$TARGET" in
        *wasm*) wasm "$BINARY" "$@" ;;
        *) "$BINARY" "$@" ;;
    esac
}

# References are relative to the test directory.
cd "$ROOT/test"
status=0
echo "Running correctness and acceptance tests"
run_tests '--gtest_filter=-*.performance' || status=$?

echo "Running performance tests (all seven formats)"
run_tests '--gtest_filter=*.performance' || status=$?

exit "$status"
