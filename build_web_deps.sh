# Build libraries needed by build_web.sh.
# These flags are based on instructions found at https://github.com/ptitSeb/gl4es/blob/master/COMPILE.md
cd external/gl4es
mkdir -p build
cd build
emcmake cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo -DNOX11=ON -DNOEGL=ON -DSTATICLIB=ON
make
cd ../../..