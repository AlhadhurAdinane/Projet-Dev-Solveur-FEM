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
├── include/
│   └── fem/
│       ├── mesh.hpp             # Classe Mesh + structs Node, ElementP1, BoundaryEdge
│       ├── element_p1.hpp       # Classe TriangleP1 (aire, gradients, matrices élémentaires)
│       ├── assembler.hpp        # Classe Assembler (assemblage K et F, flux de Neumann)
│       ├── solver.hpp           # Classe solver (Triplets, Dirichlet, solveur Eigen)
│       └── vtk_exporter.hpp     # Classe VtkExporter (sortie .vtk pour ParaView)
├── src/
│   ├── mesh.cpp
│   ├── element_p1.cpp
│   ├── assembler.cpp
│   ├── solver.cpp
│   └── vtk_exporter.cpp
├── apps/
│   └── main.cpp                 # Point d'entrée (ex. conduction thermique 2D sur carré)
└── tests/
    ├── test_mesh.cpp
    ├── test_element_p1.cpp
    └── test_convergence.cpp
```
## Comman
