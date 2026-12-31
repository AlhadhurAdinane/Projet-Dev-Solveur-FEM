/**
 * @file assembler.hpp
 * @brief Assemblage du système linéaire des éléments finis P1 pour \f$-\Delta u = f\f$.
 */
#pragma once
#include <Eigen/Sparse>
#include <functional>

#include "mesh.hpp"

/// Matrice creuse de réels double précision (Eigen).
using SpMat = Eigen::SparseMatrix<double>;

/**
 * @brief Assemble le système \f$K u = F\f$ pour \f$-\Delta u = f\f$ (éléments finis P1).
 *
 * Sur un triangle d'aire \f$A\f$ de sommets \f$(x_i, y_i)\f$, les fonctions de forme sont
 * affines et leur gradient est constant. Avec
 * \f$b_i = y_j - y_k\f$ et \f$c_i = x_k - x_j\f$ (permutation circulaire de \f$i,j,k\f$),
 * la matrice élémentaire vaut
 * \f[ K^e_{ij} = \frac{b_i b_j + c_i c_j}{4A}. \f]
 * Le second membre est calculé en évaluant \f$f\f$ au barycentre \f$G\f$ du triangle :
 * \f[ F^e_i \approx f(G)\,\frac{A}{3}. \f]
 *
 * Les conditions aux limites **ne sont pas** prises en compte ici : voir resoudre().
 *
 * @param[in]  m Maillage.
 * @param[in]  f Second membre \f$f(x, y)\f$.
 * @param[out] K Matrice de rigidité (creuse, N × N, N = nombre de nœuds).
 * @param[out] F Second membre (vecteur de taille N).
 *
 * @par Exemple
 * @code{.cpp}
 * auto f = [](double x, double y) { return 1.0; };   // f = 1
 * SpMat K;
 * Eigen::VectorXd F;
 * assembler(m, f, K, F);
 * // Vérifications : K * (vecteur de 1) = 0 et la somme de F vaut l'aire du domaine
 * @endcode
 *
 * @see resoudre(), @ref tutoriel
 */
void assembler(const Mesh& m,
               const std::function<double(double, double)>& f,
               SpMat& K,
               Eigen::VectorXd& F);
