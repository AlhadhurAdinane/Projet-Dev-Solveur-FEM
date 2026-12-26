# Projet Developpement d'un Solveur FEM

Mini solveur par **éléments finis P1** en C++17 pour l'équation de Laplace 2D
(conduction thermique stationnaire), avec maillage généré par [Gmsh](https://gmsh.info)
et algèbre linéaire creuse d'[Eigen](https://eigen.tuxfamily.org).

Projet réalisé en binôme dans le cadre du Master Ingénierie Mathématique pour le Calcul
Scientifique (Sorbonne Université).

Membre du projet : Zeliha Sevgi et Alhadhur Abdallah ADINANE

Cours de C++ -[Lien vers le cours](https://daphnegiorgi.github.io/mu5mai04/index.html)

## Problème résolu

On cherche $u$ sur un domaine $\Omega$ tel que

$$
-\Delta u = f \ \text{dans } \Omega, \qquad u = g \ \text{sur } \Gamma_D, \qquad
\partial_n u = 0 \ \text{sur } \Gamma_N .
$$

Les côtés sans condition de Dirichlet gardent la condition naturelle de Neumann homogène
(bord isolé, en thermique).

### Méthode

Sur un triangle d'aire $A$ de sommets $(x_i, y_i)$, les fonctions de forme P1 sont affines et
leur gradient est constant. Avec $b_i = y_j - y_k$ et $c_i = x_k - x_j$ (permutation circulaire
de $i,j,k$) :

$$
K^e_{ij} = \frac{b_i b_j + c_i c_j}{4A}, \qquad F^e_i = f(G)\,\frac{A}{3},
$$

où $G$ est le barycentre du triangle. Les matrices élémentaires sont assemblées dans la matrice
creuse $K$. Les conditions de Dirichlet sont imposées par relèvement
($F \leftarrow F - Kg$), puis le système est résolu par une factorisation de Cholesky creuse
(`Eigen::SimplicialLDLT`).

## Prérequis

| Outil | Rôle | Obligatoire |
|---|---|---|
| g++ (C++17) et CMake ≥ 3.16 | compilation | oui |
| [Eigen](https://eigen.tuxfamily.org) 3.3+ | algèbre linéaire creuse | oui (téléchargé automatiquement s'il est absent) |
| [Gmsh](https://gmsh.info) | génération du maillage et visualisation | oui |
| GoogleTest | tests | téléchargé automatiquement |
| gnuplot | figures PNG | non |
| Doxygen | documentation | non |

Sous Ubuntu / Debian :

```bash
sudo apt install build-essential cmake libeigen3-dev gmsh gnuplot doxygen
```

## Structure du projet

```
Projet_SolveurFEM/
├── CMakeLists.txt
├── Doxyfile                  # configuration Doxygen
├── README.md
├── meshes/
│   └── geometry.geo          # géométrie Gmsh (carré unité, h paramétrable)
├── include/
│   ├── mesh.hpp              # struct Mesh + lecture du .msh
│   ├── assembler.hpp         # matrices élémentaires P1, assemblage de K et F
│   ├── solver.hpp            # Dirichlet par tag + résolution
│   └── exporter.hpp          # export gnuplot et Gmsh
├── src/                      # implémentation (mesh, assembler, solver, exporter)               
│   ├── mesh.cpp
│   ├── assembler.cpp
│   ├── solver.cpp
│   └── exporter.cpp                     
├── apps/
│   └── main.cpp              # programme de validation
├── tests/
│   └── test_convergence.cpp  # test de convergence (GoogleTest)
├── scripts/
│   ├── plot_mesh.gp          # figure du maillage (PNG)
│   └── plot_solution.gp      # figure de la solution (PNG)
└── docs/
    └── mainpage.dox          # page d'accueil Doxygen
```


