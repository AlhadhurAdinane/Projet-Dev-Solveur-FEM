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

# Compilation optimisee par defaut (utile pour les maillages fins)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Options de projet
option(BUILD_TESTS "Compiler les tests" ON)
option(BUILD_APPS "Compiler les executables applicatifs" ON)

# Warnings stricts (sur les cibles du projet, pas sur les dependances externes)
add_library(fem_compiler_flags INTERFACE)
if(MSVC)
    target_compile_options(fem_compiler_flags INTERFACE /W4 /permissive-)
else()
    target_compile_options(fem_compiler_flags INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Dependance : Eigen
# On utilise Eigen installe sur le systeme s'il existe (sudo apt install libeigen3-dev),
# sinon on le telecharge (necessite internet a la premiere configuration).
find_package(Eigen3 3.3 QUIET NO_MODULE)
if(NOT Eigen3_FOUND)
    message(STATUS "Eigen introuvable sur le systeme : telechargement via FetchContent")
    include(FetchContent)
    FetchContent_Declare(
        eigen
        GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
        GIT_TAG 3.4.0
        GIT_SHALLOW TRUE
    )
    set(EIGEN_BUILD_DOC OFF CACHE BOOL "" FORCE)
    set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(eigen)
endif()

# Bibliotheque coeur du solveur FEM
add_library(fem_core STATIC
    src/mesh.cpp
    src/assembler.cpp
    src/solver.cpp
    src/exporter.cpp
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
    add_executable(solve
        apps/main.cpp
    )
    target_link_libraries(solve
        PRIVATE
            fem_core
    )
endif()

# Tests (GoogleTest)
if(BUILD_TESTS)
    include(FetchContent)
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
        tests/test_convergence.cpp
    )

    target_link_libraries(fem_tests
        PRIVATE
            fem_core
            GTest::gtest_main
    )

    # Le test lit les fichiers mesh_h*.msh dans le dossier de compilation.
    gtest_discover_tests(fem_tests
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    )
endif()

# Generation du maillage (a la demande)
# cmake --build build --target maillage
find_program(GMSH_EXE gmsh)
if(GMSH_EXE)
    add_custom_target(maillage
        COMMAND "${GMSH_EXE}" "${CMAKE_SOURCE_DIR}/meshes/geometry.geo"
                -2 -format msh2 -o "${CMAKE_BINARY_DIR}/mesh.msh"
        COMMENT "Generation de mesh.msh avec Gmsh"
        VERBATIM
    )
else()
    message(STATUS "gmsh introuvable : renseigner GMSH_EXE ou generer les maillages a la main")
endif()

# Maillages du test de convergence
# cmake --build build --target maillages_convergence
if(GMSH_EXE)
    set(MAILLAGES_CONV "")
    foreach(h 0.2 0.1 0.05 0.025)
        set(sortie "${CMAKE_BINARY_DIR}/mesh_h${h}.msh")
        add_custom_command(
            OUTPUT "${sortie}"
            COMMAND "${GMSH_EXE}" "${CMAKE_SOURCE_DIR}/meshes/geometry.geo"
                    -setnumber h ${h} -2 -format msh2 -o "${sortie}"
            DEPENDS "${CMAKE_SOURCE_DIR}/meshes/geometry.geo"
            VERBATIM
        )
        list(APPEND MAILLAGES_CONV ${sortie})
    endforeach()
    add_custom_target(maillages_convergence DEPENDS ${MAILLAGES_CONV})

    if(BUILD_TESTS)
        add_dependencies(fem_tests maillages_convergence)
    endif()
endif()

# Documentation Doxygen
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    add_custom_target(doc
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Generation de la documentation (docs/doxygen/html)"
        VERBATIM)
endif()

