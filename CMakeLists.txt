cmake_minimum_required(VERSION 3.10)

project(DataBindingLib VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Threads REQUIRED) # Required for Example3

include_directories(include)

add_executable(Example1 src/Example1/main.cpp)
add_executable(Example2 src/Example2/main.cpp
                        src/Example2/FileWriter.h
                        src/Example2/FileWriter.cpp)
add_executable(Example3 src/Example3/main.cpp
                        src/Example3/Consumer.h
                        src/Example3/Producer.h)
target_link_libraries(Example3 Threads::Threads)

## As we are using a portable MinGW, we need to link the static libraries
target_link_options(Example1 PRIVATE -static-libgcc -static-libstdc++ -static)
target_link_options(Example2 PRIVATE -static-libgcc -static-libstdc++ -static)
target_link_options(Example3 PRIVATE -static-libgcc -static-libstdc++ -static)
