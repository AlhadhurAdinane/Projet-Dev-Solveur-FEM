/**
 * @file mesh.hpp
 * @brief Maillage triangulaire 2D et lecture des fichiers Gmsh.
 */
#pragma once
#include <array>
#include <string>
#include <vector>

/**
 * @brief Maillage triangulaire 2D (éléments P1), lu depuis un fichier Gmsh.
 *
 * Tous les indices de nœuds sont numérotés **à partir de 0** (Gmsh numérote à partir de 1,
 * la conversion est faite à la lecture).
 *
 * Chaque arête de bord porte le numéro du groupe physique défini dans le fichier `.geo`
 * (`Physical Curve`). C'est ce numéro (le « tag ») qui permet d'appliquer des conditions
 * aux limites différentes sur chaque côté du domaine.
 */
struct Mesh {
    std::vector<std::array<double, 2>> noeuds;      ///< Coordonnées (x, y) de chaque nœud.
    std::vector<std::array<int, 3>>    triangles;   ///< Indices des 3 sommets de chaque triangle.
    std::vector<std::array<int, 2>>    aretes;      ///< Indices des 2 extrémités de chaque arête de bord.
    std::vector<int>                   tags_aretes; ///< Groupe physique de chaque arête (même taille que #aretes).

    /**
     * @brief Nœuds situés sur les arêtes portant un tag donné.
     *
     * Un nœud partagé par deux arêtes du même tag n'est renvoyé qu'une fois. Un nœud de coin
     * appartient aux deux côtés qui s'y rejoignent : il est renvoyé pour chacun des deux tags.
     *
     * @param tag Numéro du groupe physique (`Physical Curve`) du fichier `.geo`.
     * @return Indices (0-based) des nœuds, sans doublon. Vide si le tag n'existe pas.
     *
     * @par Exemple
     * @code{.cpp}
     * for (int i : m.noeuds_du_tag(1))      // nœuds du côté « bas »
     *     std::cout << m.noeuds[i][0] << " " << m.noeuds[i][1] << "\n";
     * @endcode
     */
    std::vector<int> noeuds_du_tag(int tag) const;
};

/**
 * @brief Lit un fichier de maillage Gmsh.
 *
 * Le fichier doit être au **format 2.2 ASCII**, par exemple généré avec
 * `gmsh geometry.geo -2 -format msh2 -o mesh.msh`. Seuls les segments (type 1) et les triangles
 * à 3 nœuds (type 2) sont lus, les autres éléments sont ignorés.
 *
 * @param nom Chemin du fichier `.msh`.
 * @return Le maillage lu.
 * @throws std::runtime_error si le fichier est introuvable, s'il est au format 4 ou plus,
 *         ou si le maillage est vide (groupes physiques oubliés dans le `.geo`).
 *
 * @par Exemple
 * @code{.cpp}
 * Mesh m = lire_msh("mesh.msh");
 * std::cout << m.noeuds.size() << " noeuds, " << m.triangles.size() << " triangles\n";
 * @endcode
 *
 * @see assembler(), @ref tutoriel
 */
Mesh lire_msh(const std::string& nom);
