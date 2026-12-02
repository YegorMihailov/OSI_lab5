cmake_minimum_required(VERSION 3.15)
project(lab5 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

add_library(impl1 SHARED src/lib1/impl1.c)
target_include_directories(impl1 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
set_target_properties(impl1 PROPERTIES PREFIX "lib")

add_library(impl2 SHARED src/lib2/impl2.c)
target_include_directories(impl2 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
set_target_properties(impl2 PROPERTIES PREFIX "lib")

add_executable(prog1 src/prog1.c)
target_link_libraries(prog1 PRIVATE impl1)

add_executable(prog2 src/prog2.c)
add_dependencies(prog2 impl1 impl2)
