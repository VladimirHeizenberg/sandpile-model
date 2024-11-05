add_library(sandpile sandpile.cpp field.cpp)

target_include_directories(sandpile PRIVATE ${PROJECT_SOURCE_DIR})

target_link_libraries(sandpile PRIVATE parser bmp)