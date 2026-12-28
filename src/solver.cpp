#include "solver.hpp"

#include <Eigen/SparseCholesky>
#include <stdexcept>
#include <vector>

using namespace std;

Eigen::VectorXd resoudre(SpMat K,
    Eigen::VectorXd F,
    const Mesh& m,
    const map<int, double>& dirichlet) {
    const Eigen::Index n = K.rows();
    Eigen::VectorXd g = Eigen::VectorXd::Zero(n);
    vector<bool> impose(n, false);

    if (dirichlet.empty()) {
        throw runtime_error("Aucune condition de Dirichlet");
    }

    // Repérer les nœuds de Dirichlet et stocker les valeurs prescrites
    
    for (const auto& [tag, valeur] : dirichlet) {
        const auto noeuds = m.noeuds_du_tag(tag);

        if (noeuds.empty()) {
            throw runtime_error("Tag de Dirichlet absent du maillage");
        }

        for (int i : noeuds) {
            g(i) = valeur;
            impose[i] = true;
        }
    }

    // Reporter les valeurs prescrites au second membre
    F -= K * g;

    // Conserver les coefficients entre les nœuds libres
    
    vector<Eigen::Triplet<double>> coefficients;

    for (Eigen::Index k = 0; k < K.outerSize(); ++k) {
        for (SpMat::InnerIterator it(K, k); it; ++it) {
            if (!impose[it.row()] && !impose[it.col()]) {
                coefficients.emplace_back(it.row(), it.col(), it.value());
            }
        }
    }

    // Imposer l'équation u(i) = g(i) aux nœuds de Dirichlet
    for (Eigen::Index i = 0; i < n; ++i) {
        if (impose[i]) {
            coefficients.emplace_back(i, i, 1.0);
            F(i) = g(i);
        }
    }

    K.setFromTriplets(coefficients.begin(), coefficients.end());

    Eigen::SimplicialLDLT<SpMat> solveur;
    solveur.compute(K);

    if (solveur.info() != Eigen::Success) {
        throw runtime_error("Echec de la factorisation LDLT");
    }

    Eigen::VectorXd u = solveur.solve(F);

    if (solveur.info() != Eigen::Success || !u.allFinite()) {
        throw runtime_error("Echec de la resolution");
    }

    return u;
}
