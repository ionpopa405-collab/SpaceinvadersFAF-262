cmake_minimum_required(VERSION 3.14)
project(SpaceinvadersFAF_262 C)

set(CMAKE_C_STANDARD 99)

# Necesar pentru CMake 4.x cu raylib 5.0
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

include(FetchContent)

find_package(raylib 5.0 QUIET)
if (NOT raylib_FOUND)
    FetchContent_Declare(
            raylib
            GIT_REPOSITORY https://github.com/raysan5/raylib.git
            GIT_TAG 5.5
            GIT_SHALLOW TRUE
    )
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(SpaceinvadersFAF_262
        main.c
        game_state.c
)
target_link_libraries(SpaceinvadersFAF_262 raylib)

add_custom_command(TARGET SpaceinvadersFAF_262 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:SpaceinvadersFAF_262>/assets
)

if (WIN32)
    target_link_libraries(SpaceinvadersFAF_262 winmm)
endif()