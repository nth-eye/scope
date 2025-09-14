cmake_minimum_required(VERSION 3.10.0)
project(scope VERSION 0.1.0 LANGUAGES C CXX)

add_library(scope INTERFACE)
target_include_directories(scope INTERFACE include)
target_compile_features(scope INTERFACE cxx_std_17)
target_compile_options(scope INTERFACE 
    "-Wall" 
    "-Wextra" 
    "-Wpedantic"
)

if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    add_executable(exec_scope main.cpp)
    target_link_libraries(exec_scope PRIVATE scope)
    target_compile_features(exec_scope PRIVATE cxx_std_17)
    target_compile_options(exec_scope PRIVATE
        "-Wall" 
        "-Wextra" 
        "-Wpedantic"
    )
endif()
