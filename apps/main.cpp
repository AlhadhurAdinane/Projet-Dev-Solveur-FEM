#include <algorithm>
#include <cmath>
#include <iostream>

#include "mesh.hpp"
#include "assembler.hpp"
#include "solver.hpp"
#include "exporter.hpp"

using namespace std;

int main() {
    Mesh m = lire_msh("mesh.msh");
    cout << m.noeuds.size() << " noeuds, "
        << m.triangles.size() << " triangles, "
        << m.aretes.size() << " aretes de bord\n";

    for (int tag : {1, 2, 3, 4}) {
        cout << "tag " << tag << " : "
            << m.noeuds_du_tag(tag).size() << " noeuds\n";
    }

    // Assembler le problème de Laplace avec f = 0
    SpMat K;
    Eigen::VectorXd F;
    assembler(m, [](double, double) { return 0.0; }, K, F);

    // Tag 4 : bord gauche à 1. Tag 2 : bord droit à 2
    Eigen::VectorXd u = resoudre(K, F, m, { { 4, 1.0 },{ 2, 2.0 } });

    exporter_pos(m, u, "solution.pos");
    exporter_maillage(m, "maillage");
    exporter_solution(m, u, "solution.dat");


    // Comparer la solution numérique à u(x, y) = 1 + x
    double erreur_max = 0.0;
    for (Eigen::Index i = 0; i < u.size(); ++i) {
        const double x = m.noeuds[i][0];
        const double u_exact = 1.0 + x;
        erreur_max = max(erreur_max, abs(u(i) - u_exact));
    }

    cout << "Erreur nodale maximale : " << erreur_max << '\n';

    if (erreur_max > 1e-10) {
        cerr << "Le test de la solution affine a echoue.\n";
        return 1;
    }

    return 0;
}

