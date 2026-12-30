/**
 * @file solver.hpp
 * @brief Conditions de Dirichlet et résolution du système linéaire.
 */
#pragma once
#include <map>

#include "assembler.hpp"
#include "mesh.hpp"

/**
 * @brief Impose les conditions de Dirichlet puis résout \f$K u = F\f$.
 *
 * Étapes :
 *  -# repérer les nœuds imposés grâce aux tags du maillage ;
 *  -# relèvement : \f$F \leftarrow F - K g\f$, où \f$g\f$ contient les valeurs imposées ;
 *  -# remplacer les lignes et colonnes des nœuds imposés par l'identité et fixer
 *     \f$F_i = g_i\f$ ;
 *  -# résoudre par factorisation de Cholesky creuse (Eigen::SimplicialLDLT).
 *
 * Un côté absent de @p dirichlet garde la condition naturelle de Neumann homogène
 * (\f$\partial_n u = 0\f$). Un nœud de coin appartenant à deux côtés imposés prend la valeur
 * du dernier tag de la map (ordre croissant des tags).
 *
 * @param K         Matrice de rigidité (copie : l'original n'est pas modifié).
 * @param F         Second membre (copie : l'original n'est pas modifié).
 * @param m         Maillage (fournit les nœuds de chaque tag).
 * @param dirichlet Valeur imposée de \f$u\f$ pour chaque tag : `{tag, valeur}`.
 * @return Le vecteur \f$u\f$ des valeurs aux nœuds.
 * @throws std::runtime_error si la factorisation ou la résolution échoue
 *         (par exemple si aucune condition de Dirichlet n'est imposée).
 *
 * @par Exemple
 * @code{.cpp}
 * // u = 0 en bas (tag 1), u = 1 en haut (tag 3), Neumann homogène à gauche et à droite
 * Eigen::VectorXd u = resoudre(K, F, m, {{1, 0.0}, {3, 1.0}});
 * @endcode
 *
 * @see assembler(), exporter_pos(), @ref tutoriel
 */
Eigen::VectorXd resoudre(SpMat K,
                         Eigen::VectorXd F,
                         const Mesh& m,
                         const std::map<int, double>& dirichlet);
