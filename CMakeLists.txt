cmake_minimum_required(VERSION 3.16)
project(ProjetChaleur LANGUAGES CXX)


add_executable(chaleur src/main.cpp src/mesh.cpp)
target_include_directories(chaleur PRIVATE include)
target_compile_features(chaleur PRIVATE cxx_std_17)
