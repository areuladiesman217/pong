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

## Credits

This project is based on the tutorial
[Programming a pong game in ANSI C](https://thatonegamedev.com/cpp/prgramming-a-pong-game-in-ansi-c/)
by hristo at That One Game Dev. His reference implementation is in the
[object71/Pong](https://github.com/object71/Pong) repository (`ansi-c` branch).

The core structure comes from the tutorial: the raylib window and game loop,
the pad and ball structs, the score and center-line drawing, and the basic
bounce and scoring rules.

## What I added

- A single-player mode with an AI opponent at three difficulty levels
  (easy, medium, hard), tuned through speed, reaction time and aim error.
  Medium and hard predict where the ball will land, including wall bounces.
- A start menu for choosing difficulty or two-player mode.
- A choice between a speed-up mode, where the ball and pads accelerate
  during a rally, and a steady mode with constant speed.
- A swept collision check, so fast balls no longer pass through the pads.
- A short serve delay with a "READY..." message after each point.
- A fix for the pad wrapping to the bottom of the screen at the top edge.
- Linux build instructions using CMake and vcpkg.
