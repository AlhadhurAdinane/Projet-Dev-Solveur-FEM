# Projet Developpement d'un Solveur FEM 

Solveur en C++17 pour l’équation de Poisson en deux dimensions,
discrétisée par éléments finis P1. Le problème modélise la conduction
thermique stationnaire. Le maillage est généré avec [Gmsh](https://gmsh.info)
et le système linéaire creux est résolu avec [Eigen](https://eigen.tuxfamily.org).

Projet réalisé en binôme par **Zeliha Sevgi** et **Alhadhur Abdallah ADINANE**
dans le cadre du Master Ingénierie Mathématique pour le Calcul Scientifique
à Sorbonne Université.

[Cours de C++](https://daphnegiorgi.github.io/mu5mai04/index.html)

## Problème résolu

Sur un domaine $\Omega$, on cherche une température $u$ qui vérifie

$$
-\Delta u = f \quad \text{dans } \Omega, \qquad
u = g \quad \text{sur } \Gamma_D, \qquad
\partial_n u = 0 \quad \text{sur } \Gamma_N.
$$

La température est imposée sur $\Gamma_D$. La condition de Neumann homogène
sur $\Gamma_N$ correspond à un bord isolé. Lorsque $f=0$, on retrouve
l’équation de Laplace.

### Méthode

Sur chaque triangle $T$ d’aire $A$, les fonctions de forme P1 sont affines.
Leurs gradients sont donc constants sur le triangle. En notant
$b_i=y_j-y_k$ et $c_i=x_k-x_j$, où $(i,j,k)$ est une permutation circulaire
des indices des sommets, on obtient

$$
K^e_{ij}=\frac{b_i b_j+c_i c_j}{4A}.
$$

Pour le second membre, on utilise une quadrature au barycentre $G$
du triangle :

$$
F^e_i=\int_T f\,\varphi_i\,\mathrm{d}x\,\mathrm{d}y
\approx f(G)\,\frac{A}{3}.
$$

Les contributions de chaque triangle sont assemblées dans la matrice
creuse $K$ et le vecteur $F$. Les valeurs imposées aux nœuds de Dirichlet
sont reportées au second membre par $F \leftarrow F-Kg$. On modifie ensuite
les lignes et les colonnes de ces nœuds pour imposer les valeurs de $u$,
tout en conservant la symétrie du système. La résolution est effectuée
avec `Eigen::SimplicialLDLT`.

## Prérequis

| Outil | Rôle | Nécessaire |
| --- | --- | --- |
| Compilateur C++17 (g++ ou MSVC) et CMake ≥ 3.16 | Compilation | Oui |
| [Eigen](https://eigen.tuxfamily.org) ≥ 3.3 | Algèbre linéaire creuse | Oui, téléchargé par CMake si absent |
| [Gmsh](https://gmsh.info) | Génération des maillages et visualisation | Pour générer les maillages |
| GoogleTest | Tests | Si les tests sont activés, téléchargé par CMake |
| gnuplot | Figures PNG | Facultatif |
| Doxygen | Documentation HTML | Facultatif |

Sous Ubuntu ou Debian :

```bash
sudo apt install build-essential cmake libeigen3-dev gmsh gnuplot doxygen
```

## Structure du projet

```text
Projet_SolveurFEM/
├── CMakeLists.txt
├── Doxyfile
├── README.md
├── meshes/
│   └── geometry.geo          # Géométrie du carré unité, taille de maille réglable
├── include/
│   ├── mesh.hpp              # Structure du maillage et lecture du format .msh
│   ├── assembler.hpp         # Assemblage de K et F
│   ├── solver.hpp            # Conditions de Dirichlet et résolution
│   └── exporter.hpp          # Export pour Gmsh et gnuplot
├── src/
│   ├── mesh.cpp
│   ├── assembler.cpp
│   ├── solver.cpp
│   └── exporter.cpp
├── apps/
│   └── main.cpp              # Programme de validation
├── tests/
│   └── test_convergence.cpp  # Test de convergence avec GoogleTest
├── scripts/
│   ├── plot_mesh.gp          # Figure du maillage
│   └── plot_solution.gp      # Figure des températures aux nœuds
└── docs/
    └── mainpage.dox          # Page d’accueil de la documentation Doxygen
```

