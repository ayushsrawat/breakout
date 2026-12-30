cmake_minimum_required(VERSION 3.16)
project(neon_arcade C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(neon_arcade
    src/main.c
    src/game.c
    src/player.c
    src/ball.c
    src/bricks.c
)

target_include_directories(neon_arcade PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/raylib/include"
)

target_link_libraries(neon_arcade PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/raylib/lib/libraylib.a"
)

if(APPLE)
    target_link_libraries(neon_arcade PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
        "-framework QuartzCore"
    )
elseif(UNIX)
    target_link_libraries(neon_arcade PRIVATE m pthread dl rt X11)
endif()

if(MSVC)
    target_compile_options(neon_arcade PRIVATE /W4)
else()
    target_compile_options(neon_arcade PRIVATE -Wall -Wextra -Wpedantic)
endif()
