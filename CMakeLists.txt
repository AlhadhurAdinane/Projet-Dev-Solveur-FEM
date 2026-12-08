cmake_minimum_required(VERSION 3.16)
project(ProjetChaleur LANGUAGES CXX)


add_executable(chaleur src/main.cpp src/mesh.cpp)
target_include_directories(chaleur PRIVATE include)

