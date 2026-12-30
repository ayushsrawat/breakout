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
)

if(EMSCRIPTEN)
    include(FetchContent)
    set(PLATFORM "Web" CACHE STRING "" FORCE)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.2
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)

    # Emscripten's EM_ASM macros used by raylib's web backend require -std=gnu*.
    set_target_properties(raylib PROPERTIES C_EXTENSIONS ON)

    target_compile_definitions(neon_arcade PRIVATE PLATFORM_WEB)
    target_link_libraries(neon_arcade PRIVATE raylib)

    set(WEB_SHELL_FILE "${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html")
    set_target_properties(neon_arcade PROPERTIES
        SUFFIX ".html"
        LINK_DEPENDS "${WEB_SHELL_FILE}"
    )
    target_link_options(neon_arcade PRIVATE
        -sUSE_GLFW=3
        -sALLOW_MEMORY_GROWTH=1
        --shell-file "${WEB_SHELL_FILE}"
    )
else()
    target_include_directories(neon_arcade PRIVATE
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
endif()

if(MSVC)
    target_compile_options(neon_arcade PRIVATE /W4)
else()
    target_compile_options(neon_arcade PRIVATE -Wall -Wextra -Wpedantic)
endif()
