cmake_minimum_required(VERSION 3.24)
project(retro-snake CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        5.5
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(retro_snake main.cpp)
target_link_libraries(retro_snake PRIVATE raylib)
target_compile_options(retro_snake PRIVATE -Wall -Wextra -Wpedantic)

add_custom_target(copy_snake_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/Graphics $<TARGET_FILE_DIR:retro_snake>/Graphics
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/Sounds $<TARGET_FILE_DIR:retro_snake>/Sounds
)
add_dependencies(retro_snake copy_snake_assets)