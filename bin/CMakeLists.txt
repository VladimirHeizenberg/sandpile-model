add_executable(lab3 main.cpp)

target_link_libraries(lab3 PRIVATE parser mystring sandpile)
target_include_directories(lab3 PUBLIC ${PROJECT_SOURCE_DIR})