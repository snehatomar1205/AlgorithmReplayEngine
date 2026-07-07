cmake_minimum_required(VERSION 3.8)
project(AlgorithmReplayEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES
    "src/**/*.cpp"
    "src/*.cpp"
)

add_executable(AlgorithmReplayEngine
    main.cpp
    ${SOURCES}
)

target_include_directories(AlgorithmReplayEngine PRIVATE include)

if(MSVC)
    target_compile_options(AlgorithmReplayEngine PRIVATE /W3)
else()
    target_compile_options(AlgorithmReplayEngine PRIVATE -Wall -Wextra -Wpedantic)
endif()
