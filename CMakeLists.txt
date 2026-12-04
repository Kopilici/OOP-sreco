cmake_minimum_required(VERSION 3.24)
set(CMAKE_BUILD_TYPE Debug CACHE STRING "")   # bez ovoga Raylib javlja upozorenje
project(game)

set(CMAKE_CXX_STANDARD 17)

# Raylib se preuzima s GitHuba pri prvoj konfiguraciji.
include(FetchContent)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(raylib)

# Sve datoteke iz direktorija src ulaze u program.
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.h)
add_executable(game ${SOURCES})
target_link_libraries(game raylib)
