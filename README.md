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
| Git | Téléchargement des dépendances | Si CMake doit télécharger Eigen ou GoogleTest |
| [Gmsh](https://gmsh.info) | Génération des maillages et visualisation | Pour générer les maillages |
| GoogleTest | Tests | Téléchargé par CMake si les tests sont activés |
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

### Lancer le test de convergence

Si Gmsh est détecté par CMake, les quatre maillages du test sont générés
lors de la compilation. Depuis `build`, lancer :

```sh
ctest -C Release --output-on-failure
```

Pour afficher les erreurs et l’ordre de convergence dans le terminal,
utiliser `ctest -C Release -V`.

### Visualiser la solution

Après avoir lancé le solveur, ouvrir `solution.pos` dans Gmsh pour voir
le champ de température. Pour obtenir les figures PNG, lancer les deux
scripts depuis `build` :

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

### Vérification du solveur

On fixe la température à 1 sur le bord gauche et à 2 sur le bord droit.
Les bords supérieur et inférieur sont isolés et le terme source est nul.
La solution exacte est $u(x,y)=1+x$.

Sur le maillage de 513 nœuds et 944 triangles, l’erreur nodale maximale
mesurée sous Windows est de $7{,}33\times10^{-15}$. La température augmente
de gauche à droite et reste constante dans la direction $y$.


![Maillage triangulaire du carré unité](docs/figures/maillage.png)

*Maillage du carré unité utilisé pour la vérification du solveur.*

![Température aux nœuds du maillage](docs/figures/solution.png)

*Température calculée aux nœuds. Elle augmente de 1 à 2 de gauche à droite,
comme le prévoit la solution exacte* `u(x, y) = 1 + x`.




### Test de convergence

On utilise la solution exacte $u(x,y)=1+x+\sin(\pi x)$, qui correspond
au second membre $f(x,y)=\pi^2\sin(\pi x)$.

| Paramètre de taille $h$ | Erreur $L^2$ |
| ---: | ---: |
| 0,200 | 0,0253476 |
| 0,100 | 0,00667065 |
| 0,050 | 0,00161709 |
| 0,025 | 0,000409477 |

Lorsque $h$ est divisé par deux, l’erreur est environ quatre fois plus
petite. L’ordre observé, estimé à partir du maillage le plus grossier
et du plus fin, est de 1,984. Il est proche de l’ordre deux attendu


pour les éléments finis P1 sur ce cas test.


## Structure du projet

```text
Projet-Dev-Solveur-FEM/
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
    ├── mainpage.dox          # Page d’accueil de la documentation Doxygen
    └── figures/
        ├── maillage.png
        └── solution.png
```
