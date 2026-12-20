cmake_minimum_required(VERSION 3.16)
project(msgpack_cxx_consumer LANGUAGES CXX)

# Consume msgpack-cxx the way a downstream package does. Its CMake config
# calls find_dependency(Boost), so this fails if the Boost headers do not
# come with the msgpack-cxx package.
find_package(msgpack-cxx REQUIRED CONFIG)

add_executable(consumer main.cpp)
target_compile_features(consumer PRIVATE cxx_std_11)
target_link_libraries(consumer PRIVATE msgpack-cxx)
