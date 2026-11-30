cmake_minimum_required(VERSION 4.0)
project(fig VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(fig_core
    src/lexer.cc
    src/parser.cc
    src/interpreter.cc
)
target_include_directories(fig_core PUBLIC include)

add_executable(fig src/main.cc)
target_link_libraries(fig PRIVATE fig_core)

foreach(target fig_core fig)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)    
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()
