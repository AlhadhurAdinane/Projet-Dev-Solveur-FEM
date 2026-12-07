cmake_minimum_required(VERSION 3.16)
project(ProjetChaleur LANGUAGES CXX)

add_executable(chaleur src/main.cpp)
target_compile_features(chaleur PRIVATE cxx_std_17)