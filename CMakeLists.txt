cmake_minimum_required(VERSION 3.14)

project(snake_game LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

add_executable(snake_game
        src/main.cpp
        src/Game.cpp
        src/Board.cpp
        src/Snake.cpp
        src/Food.cpp
)

target_include_directories(snake_game PRIVATE src)
target_link_libraries(snake_game PRIVATE raylib)

if (MSVC)
    target_compile_options(snake_game PRIVATE /W4)
else ()
    target_compile_options(snake_game PRIVATE -Wall -Wextra -Wpedantic)
endif ()
