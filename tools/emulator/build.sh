#!/bin/sh
# Build the comparison program in build/emulator/. Needs cmake, a C compiler,
# libpng and zlib headers, and network access to github.com for mGBA.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
out=$root/build/emulator
mkdir -p "$out"
cd "$out"
if [ ! -d mgba ]; then
    git -c advice.detachedHead=false clone --depth 1 --branch 0.10.5 \
        https://github.com/mgba-emu/mgba mgba
    test "$(git -C mgba rev-parse HEAD)" = 26b7884bc25a5933960f3cdcd98bac1ae14d42e2
    git -C mgba apply "$here/mgba-0.10.5.patch"
fi
mkdir -p mgba-build
cd mgba-build
set -- -DCMAKE_BUILD_TYPE=Release -DBUILD_STATIC=ON -DBUILD_SHARED=OFF
for option in BUILD_QT BUILD_SDL BUILD_GL BUILD_GLES2 BUILD_GLES3 USE_FFMPEG USE_DISCORD_RPC \
    USE_SQLITE3 USE_LUA ENABLE_SCRIPTING USE_ELF USE_EPOXY USE_LIBZIP USE_MINIZIP USE_LZMA \
    USE_EDITLINE USE_GDB_STUB; do
    set -- "$@" "-D$option=OFF"
done
cmake ../mgba "$@" > cmake.log
make -j"${JOBS:-2}" mgba > make.log 2>&1 || { tail -20 make.log; exit 1; }
cd ..
# The library is compiled with these options; its headers need the same ones.
defines=$(sed -n 's/^C_DEFINES = //p' mgba-build/CMakeFiles/mgba.dir/flags.make)
eval "${CC:-cc} -O2 -o pair $defines -Imgba/include -Imgba-build/include -Imgba/src \
    \"$here/pair.c\" mgba-build/libmgba.a -lpng -lz -lm -lpthread"
echo "built $out/pair"
