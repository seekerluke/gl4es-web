cd external/gl4es
mkdir -p build
cd build
emcmake cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo -DNOX11=ON -DNOEGL=ON -DSTATICLIB=ON
make
cd ../../..