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

fetch googletest-1.17.0 https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz

G="$DEPS/googletest-1.17.0/googletest"

# Separate object directories prevent basename collisions and stale objects
# from the previous build script from entering the linker.
OBJ="$BUILD/obj/$TARGET"
mkdir -p "$OBJ/gtest" "$OBJ/rasta" "$OBJ/test"

# The same pinned test-only decoder is checked in for every host.
STB="$ROOT/test/vendor"
mkdir -p "$OBJ/stb"
# Keep the existing WASI cache key; the decoder and compile flags are unchanged.
PNG_FLAGS="-DRASTA_TEST_STB_PNG"
PNG_INCLUDE="$STB"
PNG_STEPS="stb_png"

# Compile flags are unchanged from the previous script. Keep its objects
# on the first run; invalidate them if the compile configuration changes.
COMPILE_CONFIG="$CC|$CXX|$TARGET|$COMPILE_FLAGS|$GTEST_FLAGS|$PNG_FLAGS|rasta-O3-cxx11|test-O3-cxx17|gtest-O0-cxx17|png-O2|v1"
if [ -f "$OBJ/.compile-config" ] && [ "$(cat "$OBJ/.compile-config")" != "$COMPILE_CONFIG" ]; then
    rm -rf "$OBJ"
    mkdir -p "$OBJ/gtest" "$OBJ/rasta" "$OBJ/test" "$OBJ/stb"
fi
printf '%s\n' "$COMPILE_CONFIG" > "$OBJ/.compile-config"

G_SOURCES="gtest-assertion-result gtest-death-test gtest-filepath gtest-matchers gtest-port gtest-printers gtest-test-part gtest-typed-test gtest gtest_main"

cd "$ROOT"
set -- $PNG_STEPS $G_SOURCES src/*.cpp test/*/*.cpp test/*.cpp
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
    if [ ! -f "$object" ] || [ "$source" -nt "$object" ]; then
        rebuild=1
    fi
    case "$source" in
        "$ROOT"/src/*|"$ROOT"/test/*)
            for header in "$ROOT"/include/*.h "$ROOT"/test/*.h "$STB"/stb_image.h; do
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

echo "Building PNG decoder (stb_image)"
compile "$OBJ/stb/stb_png.o" "$STB/stb_png.c" "$CC" -O2 $COMPILE_FLAGS -I"$STB"
set -- "$@" "$OBJ/stb/stb_png.o"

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
# The positional arguments currently contain only common objects.
# For WASI keep them separate from the per-suite test objects.
for file in test/*/*.cpp test/*.cpp; do
    output="$OBJ/$file.o"
    mkdir -p "$(dirname "$output")"
    compile "$output" "$ROOT/$file" "$CXX" -O3 -std=c++17 \
        $COMPILE_FLAGS $GTEST_FLAGS -I"$ROOT/include" -I"$ROOT/test" \
        -I"$G/include" $PNG_FLAGS -I"$PNG_INCLUDE"
    case "$TARGET" in
        *wasm*) ;;
        *) set -- "$@" "$output" ;;
    esac
done

# a-Shell's linker runs inside the iOS app. Avoid linking directly from
# the Working Copy File Provider and restore the previously working flags.
link_wasi_local()
{
    binary="$1"
    shift
    log="$BUILD/link-${binary##*/}.log"
    cd "$ROOT" || return 1
    scratch=$(mktemp -d "${TMPDIR:-/tmp}/rasta-link.XXXXXX") || return 1

    # Stage objects using short local paths.
    n=0
    for object in "$@"; do
        n=$((n + 1))
        if ! cp "$object" "$scratch/$n.o" || [ ! -s "$scratch/$n.o" ]; then
            echo "Cannot stage object: $object" >&2
            rm -rf "$scratch"
            return 1
        fi
    done

    # Do not rely on subshell isolation: a-Shell can share the cwd.
    cd "$scratch" || return 1
    link_status=0
    "$CXX" -v ./*.o $LINK_FLAGS -o result.wasm > "$log" 2>&1 || link_status=$?

    # Restore a valid cwd BEFORE removing the temporary directory,
    # even when the linker fails.
    cd "$ROOT" || return 1
    if [ "$link_status" -eq 0 ] && [ -s "$scratch/result.wasm" ]; then
        cp "$scratch/result.wasm" "$binary.tmp" || link_status=1
        if [ "$link_status" -eq 0 ]; then
            mv "$binary.tmp" "$binary" || link_status=1
        fi
    else
        link_status=1
    fi

    rm -rf "$scratch"
    if [ "$link_status" -ne 0 ]; then
        echo "WASI linker failed. Diagnostic log: $log"
        if [ -f "$log" ]; then cat "$log"; fi
        return "$link_status"
    fi
}

link()
{
    binary="$1"
    shift
    relink=0
    if [ ! -s "$binary" ] || [ "$ROOT/build.sh" -nt "$binary" ]; then relink=1; fi
    for object in "$@"; do
        if [ "$object" -nt "$binary" ]; then relink=1; fi
    done
    if [ "$relink" -eq 0 ]; then
        echo "CACHED link ${binary##*/}"
        return
    fi
    echo "Linking ${binary##*/}"
    case "$TARGET" in
        *wasm*) link_wasi_local "$binary" "$@" ;;
        *)
            "$CXX" "$@" $COMPILE_FLAGS $LINK_FLAGS -o "$binary.tmp"
            mv "$binary.tmp" "$binary"
            ;;
    esac
}

link_suite()
{
    suite="$1"
    shift
    if [ "$suite" = Primitives ]; then
        for file in test/*.cpp; do
            set -- "$@" "$OBJ/$file.o"
        done
    else
        for file in test/"$suite"/*.cpp; do
            set -- "$@" "$OBJ/$file.o"
        done
    fi
    link "$BUILD/tests-$suite.wasm" "$@"
}

FORMATS="BPP1 BPP2 BPP4 BPP8 RGB565 RGB888 RGBA8888"
case "$TARGET" in
    *wasm*)
        # Link eight smaller executables instead of one large executable.
        # Successful links are cached, so a restart can resume this phase.
        for format in $FORMATS Primitives; do
            link_suite "$format" "$@"
        done
        ;;
    *) link "$BINARY" "$@" ;;
esac
echo "Build complete"

# References are relative to the test directory.
cd "$ROOT/test"
status=0
echo "Running correctness and acceptance tests"
case "$TARGET" in
    *wasm*)
        for format in $FORMATS Primitives; do
            wasm "$BUILD/tests-$format.wasm" '--gtest_filter=-*.performance' || status=$?
        done
        ;;
    *) "$BINARY" '--gtest_filter=-*.performance' || status=$? ;;
esac

echo "Running performance tests (all seven formats)"
case "$TARGET" in
    *wasm*)
        for format in $FORMATS; do
            wasm "$BUILD/tests-$format.wasm" '--gtest_filter=*.performance' || status=$?
        done
        ;;
    *) "$BINARY" '--gtest_filter=*.performance' || status=$? ;;
esac

exit "$status"
