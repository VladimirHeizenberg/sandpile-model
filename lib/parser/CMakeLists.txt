add_library(parser parser.cpp)

target_include_directories(parser PRIVATE ${PROJECT_SOURCE_DIR})

target_link_libraries(parser PRIVATE mystring)