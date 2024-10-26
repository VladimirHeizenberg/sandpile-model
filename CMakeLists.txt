cmake_minimum_required(VERSION 3.5.0)
project(labwork1 VERSION 0.1.0 LANGUAGES C CXX)

SET(CMAKE_CXX_STANDARD 23)

add_subdirectory(lib)

add_executable(lab3 main.cpp)


target_link_libraries(lab3 PUBLIC parser mystring sandpile)