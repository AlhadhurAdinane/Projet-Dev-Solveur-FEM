/**
 * @file exporter.hpp
 * @brief Export du maillage et de la solution pour gnuplot et Gmsh.
 */
#pragma once
#include <Eigen/Dense>
#include <string>

#include "mesh.hpp"

/**
 * @brief Écrit le maillage au format gnuplot.
 *
 * Crée deux fichiers :
 *  - `<prefixe>_triangles.dat` : contour de chaque triangle (une polyligne par triangle) ;
 *  - `<prefixe>_bord.dat` : segments de bord.
 *
 * @param m       Maillage.
 * @param prefixe Préfixe des fichiers de sortie.
 * @throws std::runtime_error si un fichier ne peut pas être écrit.
 */
void exporter_maillage(const Mesh& m, const std::string& prefixe);

/**
 * @brief Écrit la solution au format gnuplot : une ligne `x y u` par nœud.
 *
 * @param m       Maillage.
 * @param u       Valeurs de la solution aux nœuds (taille = nombre de nœuds).
 * @param fichier Fichier de sortie.
 * @throws std::runtime_error si le fichier ne peut pas être écrit.
 *
 * @par Exemple
 * @code{.cpp}
 * exporter_solution(m, u, "solution.dat");
 * @endcode
 * @code{.sh}
 * gnuplot -e "fichier='solution.dat'; sortie='solution.png'" ../scripts/plot_solution.gp
 * @endcode
 */
void exporter_solution(const Mesh& m, const Eigen::VectorXd& u, const std::string& fichier);

/**
 * @brief Écrit la solution au format Gmsh (`.pos`).
 *
 * Gmsh interpole linéairement \f$u\f$ dans chaque triangle : l'affichage est donc exactement
 * la solution P1, sans lissage. Visualisation : `gmsh fichier.pos`.
 *
 * @param m       Maillage.
 * @param u       Valeurs de la solution aux nœuds (taille = nombre de nœuds).
 * @param fichier Fichier de sortie.
 * @throws std::runtime_error si le fichier ne peut pas être écrit.
 *
 * @par Exemple
 * @code{.cpp}
 * exporter_pos(m, u, "solution.pos");
 * @endcode
 * @code{.sh}
 * gmsh solution.pos              # la solution
 * gmsh mesh.msh solution.pos     # solution et maillage superposés
 * @endcode
 *
 * @see @ref tutoriel
 */
void exporter_pos(const Mesh& m, const Eigen::VectorXd& u, const std::string& fichier);
