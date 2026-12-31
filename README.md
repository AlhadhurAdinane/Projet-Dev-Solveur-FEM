# Développement d’un solveur FEM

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
| Compilateur C++17 (`g++` ou MSVC) et CMake ≥ 3.16 | Compilation | Oui |
| [Eigen](https://eigen.tuxfamily.org) ≥ 3.3 | Algèbre linéaire creuse | Oui, téléchargé par CMake si absent |
| Git | Téléchargement des dépendances | Si CMake doit télécharger Eigen ou Catch2 |
| [Gmsh](https://gmsh.info) | Génération des maillages et visualisation | Pour générer les maillages |
| [Catch2](https://github.com/catchorg/Catch2) v3.8.1 | Tests | Téléchargé par CMake si les tests sont activés |
| gnuplot | Création des figures PNG | Facultatif |
| Doxygen | Génération de la documentation HTML | Facultatif |

Sous Ubuntu ou Debian :

```bash
sudo apt install build-essential cmake git libeigen3-dev gmsh gnuplot doxygen
```

## Utilisation

### Compiler le projet

Depuis la racine du dépôt, configurer le projet avec CMake. Sous Windows,
utiliser le terminal développeur de Visual Studio.

```sh
cmake -S . -B build -DBUILD_TESTS=ON
```

Si CMake ne trouve pas Gmsh, relancer la configuration en indiquant le
chemin vers l’exécutable. Sous Windows, par exemple :

```cmd
cmake -S . -B build -DBUILD_TESTS=ON -DGMSH_EXE="C:/chemin/vers/gmsh.exe"
```

Une fois la configuration terminée, compiler le projet :

```sh
cmake --build build --config Release
```

### Générer le maillage et lancer le solveur

Depuis la racine du dépôt, générer le maillage du carré unité, puis
entrer dans le dossier `build` :

```sh
cmake --build build --config Release --target maillage
cd build
```

Avec Visual Studio, lancer `.\Release\solve.exe`. Sous Linux, lancer
`./solve`. Le programme lit `mesh.msh` dans le dossier courant.

### Lancer les tests de convergence

Les deux tests de convergence sont réalisés avec Catch2.
Ils vérifient que l'erreur $L^2$ diminue lors du raffinement
du maillage et que l'ordre de convergence est proche de 2.

Si Gmsh est détecté par CMake, les quatre maillages utilisés
par les tests sont générés lors de la compilation.

Sinon, les fichiers `mesh_h0.2.msh`, `mesh_h0.1.msh`,
`mesh_h0.05.msh` et `mesh_h0.025.msh` doivent être générés
manuellement et placés dans le dossier `build`.

Depuis `build`, lancer :

```sh
ctest -C Release --output-on-failure
```

Pour afficher les erreurs et l'ordre de convergence de chaque test,
utiliser :

```sh
ctest -C Release -V
```

Les deux tests ont été exécutés avec succès sous Windows :

```text
100% tests passed, 0 tests failed out of 2
```

### Intégration continue (CI)

Nous utilisons GitHub Actions pour compiler le projet
et lancer les tests automatiquement.

Le fichier `.github/workflows/ci.yml` permet d'installer
les dépendances, de configurer et compiler le projet avec CMake
et de lancer les tests de convergence avec CTest.

Le workflow se lance à chaque push et lors d'une pull request
vers la branche `main`.


### Visualiser les solutions

Après avoir lancé le solveur, ouvrir dans Gmsh les fichiers produits
dans `build` :

- `solution.pos` pour le cas affine sans source.
- `solution_2d.pos` pour le cas sinusoïdal en deux dimensions.

Dans Gmsh, `Alt + E` permet d’afficher les contours des triangles sur
le champ de température.

Pour produire les figures gnuplot du maillage et des températures aux
nœuds du cas affine, lancer les scripts depuis `build` :

```sh
gnuplot ../scripts/plot_mesh.gp
gnuplot ../scripts/plot_solution.gp
```

Les fichiers `maillage.png` et `solution.png` sont créés dans `build`.

### Générer la documentation

Si Doxygen est installé et détecté par CMake, lancer cette commande
depuis la racine du dépôt :

```sh
cmake --build build --target doc
```

Ouvrir ensuite `docs/doxygen/html/index.html`.

## Résultats numériques

### Vérification du solveur sur le cas affine

On fixe la température à 1 sur le bord gauche et à 2 sur le bord droit.
Les bords supérieur et inférieur sont isolés et le terme source est nul.
La solution exacte est $u(x,y)=1+x$.

Sur le maillage de 513 nœuds et 944 triangles, l’erreur nodale maximale
mesurée sous Windows est de $7{,}33\times10^{-15}$.

![Maillage triangulaire du carré unité](docs/figures/maillage.png)

*Maillage du carré unité utilisé pour la vérification du solveur.*

![Champ de température du cas affine dans Gmsh](docs/figures/solution_gmsh_affine.png)

*La température augmente de 1 à 2 de gauche à droite. Les contours des
triangles sont superposés au champ de température.*

### Convergence pour une solution dépendant de x

Le premier test utilise la solution exacte $u(x,y)=1+x+\sin(\pi x)$,
avec $f(x,y)=\pi^2\sin(\pi x)$. Les conditions aux bords sont les mêmes
que dans le cas affine.

| Paramètre de taille $h$ | Erreur $L^2$ |
| ---: | ---: |
| 0,200 | 0,0253476 |
| 0,100 | 0,00667065 |
| 0,050 | 0,00161709 |
| 0,025 | 0,000409477 |

L’erreur diminue à chaque raffinement. Lorsque $h$ est divisé par deux,
l’erreur est environ quatre fois plus petite. L’ordre observé est de **1,984**.

### Convergence pour le cas sinusoïdal en deux dimensions

Le second test utilise la solution exacte

$$
u(x,y)=\sin(\pi x)\sin(\pi y),
\qquad
f(x,y)=2\pi^2\sin(\pi x)\sin(\pi y).
$$

On impose une température nulle sur les quatre bords de la plaque.

| Paramètre de taille $h$ | Erreur $L^2$ |
| ---: | ---: |
| 0,200 | 0,03373 |
| 0,100 | 0,00904475 |
| 0,050 | 0,00234772 |
| 0,025 | 0,000583113 |

L’ordre observé est de **1,951**. Les deux tests donnent un ordre proche
de deux en norme $L^2$, comme attendu pour les éléments finis P1 sur ces
cas tests.

![Champ de température du cas sinusoïdal dans Gmsh](docs/figures/solution_gmsh_sinus.png)

*La température est nulle sur les bords et atteint environ 1 au centre de la plaque.*

## Structure du projet

```text
Projet-Dev-Solveur-FEM/
├── .github/
│   └── workflows/
│       └── ci.yml              # Intégration continue
├── .gitignore
├── CMakeLists.txt
├── Doxyfile
├── README.md
├── meshes/
│   └── geometry.geo            # Géométrie du carré unité, taille de maille réglable
├── include/
│   ├── mesh.hpp                # Structure du maillage et lecture du format .msh
│   ├── assembler.hpp           # Assemblage de K et F
│   ├── solver.hpp              # Conditions de Dirichlet et résolution
│   └── exporter.hpp            # Export pour Gmsh et gnuplot
├── src/
│   ├── mesh.cpp
│   ├── assembler.cpp
│   ├── solver.cpp
│   └── exporter.cpp
├── apps/
│   └── main.cpp                # Résolution et export des deux cas
├── tests/
│   └── test_convergence.cpp    # Deux tests de convergence avec Catch2
├── scripts/
│   ├── plot_mesh.gp            # Figure du maillage
│   └── plot_solution.gp        # Figure des températures aux nœuds
└── docs/
    ├── mainpage.dox            # Page d’accueil de la documentation Doxygen
    ├── tutoriel.dox            # Tutoriel d'utilisation du solveur
    └── figures/
        ├── maillage.png
        ├── solution.png
        ├── solution_gmsh_affine.png
        └── solution_gmsh_sinus.png
```
