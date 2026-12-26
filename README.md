# Projet Developpement d'un Solveur FEM





Cours de C++ -[Lien vers le cours](https://daphnegiorgi.github.io/mu5mai04/index.html)

Membre du projet : Zeliha Sevgi et Alhadhur Abdallah ADINANE



## Objectif du projet



L’objectif est de développer un solveur en C++ pour résoudre l’équation de la chaleur par la méthode des éléments finis. Nous testerons le solveur sur un cas  pour vérifier les résultats numériques.

## Structure du projet
```text
fem-solver-cpp/
├── CMakeLists.txt
├── .gitignore
├── README.md
├── meshes/
│   └── geometry.geo
├── include/
│   ├── mesh.hpp          # struct Mesh + lecture du .msh de Gmsh
│   ├── assembler.hpp     # matrice élémentaire P1 + assemblage de K et F
│   ├── solver.hpp        # conditions de Dirichlet + résolution (Eigen)
│   └── exporter.hpp      # export gnuplot (maillage et solution)
├── src/
│   ├── mesh.cpp
│   ├── assembler.cpp
│   ├── solver.cpp
│   └── exporter.cpp
├── apps/
│   └── main.cpp
├── scripts/
│   ├── plot_mesh.gp
│   └── plot_solution.gp
└── tests/
    └── test_convergence.cpp
    
```

