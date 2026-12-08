cmake_minimum_required(VERSION 3.16)

project(Projet_SolveurFEM
    VERSION 0.1.0
    DESCRIPTION "Mini solveur Elements Finis (FEM) 2D P1 en C++17"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options de projet
option(BUILD_TESTS "Compiler les tests unitaires et d'integration" ON)
option(BUILD_APPS "Compiler les executables applicatifs" ON)

# Warnings stricts (a activer sur les cibles du projet, pas sur les dependances externes)
add_library(fem_compiler_flags INTERFACE)
if(MSVC)
    target_compile_options(fem_compiler_flags INTERFACE /W4 /permissive-)
else()
    target_compile_options(fem_compiler_flags INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Dependances via FetchContent 
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

# Eigen (algebre lineaire creuse et dense)
FetchContent_Declare(
    eigen
    GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
    GIT_TAG 3.4.0
    GIT_SHALLOW TRUE
)
set(EIGEN_BUILD_DOC OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(eigen)

# Bibliotheque coeur du solveur FEM
add_library(fem_core STATIC
    src/mesh.cpp
    src/element_p1.cpp
    src/assembler.cpp
    src/solver.cpp
    src/vtk_exporter.cpp
)

target_include_directories(fem_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(fem_core
    PUBLIC
        Eigen3::Eigen
        fem_compiler_flags
)

# Executable principal
if(BUILD_APPS)
    add_executable(fem_heat_2d
        apps/main.cpp
    )
    target_link_libraries(fem_heat_2d
        PRIVATE
            fem_core
    )
endif()

# Tests (GoogleTest) 
if(BUILD_TESTS)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
        GIT_SHALLOW TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    include(GoogleTest)

    add_executable(fem_tests
        tests/test_mesh.cpp
        tests/test_element_p1.cpp
        tests/test_convergence.cpp
    )

    target_link_libraries(fem_tests
        PRIVATE
            fem_core
            GTest::gtest_main
    )

    gtest_discover_tests(fem_tests)
endif()
