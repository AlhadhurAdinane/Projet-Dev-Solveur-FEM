#pragma once
#include <Eigen/Sparse>
#include <functional>

#include "mesh.hpp"

using SpMat = Eigen::SparseMatrix<double>;

// Assemble le systeme K u = F pour -Delta u = f (elements finis P1).
//   K : matrice de rigidite (creuse, taille N x N)
//   F : second membre (taille N), integrale de f * phi_i
// Les conditions aux limites ne sont PAS prises en compte ici (voir solver).

void assembler(const Mesh& m,
               const std::function<double(double, double)>& f,
               SpMat& K,
               Eigen::VectorXd& F);

