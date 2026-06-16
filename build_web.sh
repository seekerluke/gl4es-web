mkdir -p dist
emcc \
    main.c \
    external/gl4es/lib/libGL.a \
    -o dist/index.html \
    -I external/gl4es/include \
    -s FULL_ES2=1 \
    -lGL \
    --use-port=sdl3