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
        ;;
    *)
        BINARY="$BUILD/tests"
        GTEST_FLAGS="-DGTEST_HAS_PTHREAD=0"
        LINK_FLAGS=""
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
    fi
}

fetch zlib-1.3.1 https://github.com/madler/zlib/archive/refs/tags/v1.3.1.tar.gz
fetch libpng-1.6.59 https://github.com/pnggroup/libpng/archive/refs/tags/v1.6.59.tar.gz
fetch googletest-1.17.0 https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz

Z="$DEPS/zlib-1.3.1"
P="$DEPS/libpng-1.6.59"
G="$DEPS/googletest-1.17.0/googletest"

echo "Building zlib + libpng"
cp "$P/scripts/pnglibconf.h.prebuilt" "$P/pnglibconf.h"
cd "$BUILD/obj"
"$CC" -O2 -DZ_SOLO -I"$Z" -c \
    "$Z/adler32.c" "$Z/compress.c" "$Z/crc32.c" "$Z/deflate.c" \
    "$Z/infback.c" "$Z/inffast.c" "$Z/inflate.c" "$Z/inftrees.c" \
    "$Z/trees.c" "$Z/uncompr.c" "$Z/zutil.c"
"$CC" -O2 -DZ_SOLO -I"$Z" -I"$P" -c \
    "$P/png.c" "$P/pngerror.c" "$P/pngget.c" "$P/pngmem.c" \
    "$P/pngpread.c" "$P/pngread.c" "$P/pngrio.c" "$P/pngrtran.c" \
    "$P/pngrutil.c" "$P/pngset.c" "$P/pngtrans.c" "$P/pngwio.c" \
    "$P/pngwrite.c" "$P/pngwtran.c" "$P/pngwutil.c"

echo "Building RASTA (C++11)"
"$CXX" -O3 -std=c++11 -I"$ROOT/include" -c "$ROOT/src/rasta.cpp" -o rasta.o

echo "Building GoogleTest and all tests (C++17)"
# GTEST_FLAGS is intentionally word-split into individual compiler flags.
"$CXX" -O2 -std=c++17 $GTEST_FLAGS -I"$G" -I"$G/include" \
    -c "$G/src/gtest-all.cc" "$G/src/gtest_main.cc"

cd "$ROOT"
"$CXX" -O3 -std=c++17 $GTEST_FLAGS -Iinclude -Itest -I"$G/include" -I"$P" -I"$Z" \
    test/*/*.cpp test/*.cpp "$BUILD"/obj/*.o $LINK_FLAGS -o "$BINARY"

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
