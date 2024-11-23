add_library(bmp bmp.cpp)

target_include_directories(bmp PRIVATE ${PROJECT_SOURCE_DIR})

target_link_libraries(bmp PRIVATE mystring)