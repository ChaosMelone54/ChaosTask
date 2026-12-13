cmake_minimum_required(VERSION 3.10)

project(chaostask)

add_executable(chaostask main.cpp)

install(TARGETS chaostask RUNTIME DESTINATION bin)
