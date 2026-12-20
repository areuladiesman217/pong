
project(Pong LANGUAGES C)

add_executable(Pong
    src/main.h
    src/main.c
    src/pad.h
    src/pad.c
    src/ball.h
    src/ball.c
    src/ai.h
    src/ai.c
)

target_link_libraries(Pong PRIVATE raylib)
