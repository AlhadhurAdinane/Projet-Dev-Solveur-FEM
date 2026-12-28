#include "assembler.hpp"

#include <iostream>
#include <array>
#include <cmath>
#include <vector>

// Matrice elementaire P1 d'un triangle de sommets (x[i], y[i]).
// Sur un triangle d'aire A, les fonctions de forme sont affines et leur gradient est constant :
//     grad(phi_i) = (b_i, c_i) / (2A)
//     Ke(i,j) = integrale de grad(phi_i).grad(phi_j) = (b_i*b_j + c_i*c_j) / (4A)

static void matrice_elementaire(const double x[3], const double y[3],
                                std::array<std::array<double, 3>, 3>& Ke,
                                double& aire) {
    double b[3] = {y[1] - y[2], y[2] - y[0], y[0] - y[1]};
    double c[3] = {x[2] - x[1], x[0] - x[2], x[1] - x[0]};

    aire = 0.5 * std::abs((x[1] - x[0]) * (y[2] - y[0]) - (x[2] - x[0]) * (y[1] - y[0]));

    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            Ke[i][j] = (b[i] * b[j] + c[i] * c[j]) / (4.0 * aire);
}


void assembler(const Mesh& m,
               const std::function<double(double, double)>& f,
               SpMat& K,
               Eigen::VectorXd& F) {
    const int N = static_cast<int>(m.noeuds.size());

    std::vector<Eigen::Triplet<double>> triplets;
    triplets.reserve(9 * m.triangles.size());
    F = Eigen::VectorXd::Zero(N);

    for (const auto& t : m.triangles) {
        double x[3], y[3];
        for (int i = 0; i < 3; ++i) {
            x[i] = m.noeuds[t[i]][0];
            y[i] = m.noeuds[t[i]][1];
        }

        std::array<std::array<double, 3>, 3> Ke;
        double aire;
        matrice_elementaire(x, y, Ke, aire);

        // Second membre : f evalue au barycentre, integrale de phi_i = aire / 3
        double xb = (x[0] + x[1] + x[2]) / 3.0;
        double yb = (y[0] + y[1] + y[2]) / 3.0;
        double fb = f(xb, yb);

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j)
                triplets.emplace_back(t[i], t[j], Ke[i][j]);
            F(t[i]) += fb * aire / 3.0;
        }
    }

    K.resize(N, N);
    K.setFromTriplets(triplets.begin(), triplets.end());   // somme les doublons
}
 
