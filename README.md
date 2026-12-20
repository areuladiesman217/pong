# Pong

Pong in C with raylib. Features an AI with three difficulty levels,
a two-player mode, and an optional speed-up mode.

## Build (Linux)

    git clone git@github.com:areuladiesman217/pong.git
    cd pong
    git clone https://github.com/microsoft/vcpkg.git
    ./vcpkg/bootstrap-vcpkg.sh
    ./vcpkg/vcpkg install raylib
    cmake -B build -DCMAKE_TOOLCHAIN_FILE=$PWD/vcpkg/scripts/buildsystems/vcpkg.cmake
    cmake --build build
    ./build/Pong/Pong

## Controls

- Left pad: W / S
- Right pad: Up / Down
- Menu: 1-3 AI difficulty, 4 two players, SPACE speed mode, M back to menu
