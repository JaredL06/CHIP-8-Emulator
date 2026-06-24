cmake_minimum_required(VERSION 3.20)
project(CHIP8)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)

add_executable(CHIP8 main.cpp
    chip8.cpp)

target_link_libraries(CHIP8 PRIVATE SDL2::SDL2main SDL2::SDL2)

target_link_options(CHIP8 PRIVATE -static -static-libgcc -static-libstdc++)

add_custom_command(TARGET CHIP8 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "C:/msys64/mingw64/bin/SDL2.dll"
    $<TARGET_FILE_DIR:CHIP8>
)