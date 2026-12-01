cmake_minimum_required(VERSION 3.16)
project(opengl VERSION 1.0 LANGUAGES C CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(glfw3 REQUIRED)

file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.c)
add_executable(opengl ${SOURCES})

target_include_directories(opengl PRIVATE include)

target_link_libraries(opengl PRIVATE glfw ${CMAKE_DL_LIBS})

target_compile_options(opengl PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)
