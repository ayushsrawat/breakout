cmake_minimum_required(VERSION 3.16)
project(neon_arcade C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Prefer an installed raylib package, fall back to pkg-config, then thirdparty/raylib.
find_package(raylib QUIET)

if(NOT raylib_FOUND)
    find_package(PkgConfig QUIET)
    if(PKG_CONFIG_FOUND)
        pkg_check_modules(RAYLIB QUIET raylib)
    endif()
endif()

add_executable(neon_arcade
    src/main.c
    src/game.c
    src/player.c
    src/ball.c
    src/bricks.c
)

target_include_directories(neon_arcade PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(raylib_FOUND)
    message(STATUS "Using installed raylib package")
    target_link_libraries(neon_arcade PRIVATE raylib)
elseif(RAYLIB_FOUND)
    message(STATUS "Using raylib via pkg-config")
    target_include_directories(neon_arcade PRIVATE ${RAYLIB_INCLUDE_DIRS})
    target_link_directories(neon_arcade PRIVATE ${RAYLIB_LIBRARY_DIRS})
    target_link_libraries(neon_arcade PRIVATE ${RAYLIB_LIBRARIES})
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/raylib/include/raylib.h")
    message(STATUS "Using vendored raylib in thirdparty/raylib")
    target_include_directories(neon_arcade PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/raylib/include")
    target_link_libraries(neon_arcade PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/raylib/lib/libraylib.a")
else()
    message(FATAL_ERROR "raylib not found. Install raylib (e.g. brew install raylib) or place it in thirdparty/raylib.")
endif()

if(APPLE)
    target_link_libraries(neon_arcade PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
elseif(UNIX)
    target_link_libraries(neon_arcade PRIVATE m pthread dl rt X11)
endif()

if(MSVC)
    target_compile_options(neon_arcade PRIVATE /W4)
else()
    target_compile_options(neon_arcade PRIVATE -Wall -Wextra -Wpedantic)
endif()
