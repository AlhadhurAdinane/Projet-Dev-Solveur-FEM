
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <array>
#include <cmath>
#include <functional>
#include <iostream>
#include <map>

#include "assembler.hpp"
#include "solver.hpp"

using namespace std;

static const double pi = acos(-1.0);

static double solution_exacte_x(double x, double) {
    return 1.0 + x + sin(pi * x);
}

static double second_membre_x(double x, double) {
    return pi * pi * sin(pi * x);
}

static double solution_exacte_sinus(double x, double y) {
    return sin(pi * x) * sin(pi * y);
}

static double second_membre_sinus(double x, double y) {
    return 2.0 * pi * pi * solution_exacte_sinus(x, y);
}

static double erreur_l2(const Mesh& m, const Eigen::VectorXd& u,
    const function<double(double, double)>& exacte) {
    double somme = 0.0;

    for (const auto& t : m.triangles) {
        const auto& a = m.noeuds[t[0]];
        const auto& b = m.noeuds[t[1]];
        const auto& c = m.noeuds[t[2]];
        const double aire = 0.5 * abs((b[0] - a[0]) * (c[1] - a[1])
            - (c[0] - a[0]) * (b[1] - a[1]));

        // Quadrature aux trois milieux des côtés
        for (int i = 0; i < 3; ++i) {
            const int j = t[i];
            const int k = t[(i + 1) % 3];
            const double x = (m.noeuds[j][0] + m.noeuds[k][0]) / 2.0;
            const double y = (m.noeuds[j][1] + m.noeuds[k][1]) / 2.0;
            const double uh = (u(j) + u(k)) / 2.0;
            const double difference = uh - exacte(x, y);
            somme += aire / 3.0 * difference * difference;
        }
    }

    return sqrt(somme);
}

static void verifier_convergence(const function<double(double, double)>& source,
    const function<double(double, double)>& exacte,
    const map<int, double>& dirichlet) {
    const array<const char*, 4> fichiers = {
        "mesh_h0.2.msh", "mesh_h0.1.msh", "mesh_h0.05.msh", "mesh_h0.025.msh"
    };
    array<double, 4> erreurs{};

    for (size_t i = 0; i < fichiers.size(); ++i) {
        INFO("Maillage : " << fichiers[i]);
        const Mesh m = lire_msh(fichiers[i]);

        SpMat K;
        Eigen::VectorXd F;
        assembler(m, source, K, F);
        const Eigen::VectorXd u = resoudre(K, F, m, dirichlet);

        erreurs[i] = erreur_l2(m, u, exacte);
        cout << fichiers[i] << " : erreur L2 = " << erreurs[i] << '\n';

        REQUIRE(erreurs[i] > 0.0);
        if (i > 0) {
            CHECK(erreurs[i] < erreurs[i - 1]);
        }
    }

    // Le paramètre de taille h est divisé par 8 entre les deux extrêmes
    const double ordre = log(erreurs.front() / erreurs.back()) / log(8.0);
    cout << "Ordre observe : " << ordre << '\n';
    CHECK(ordre == Catch::Approx(2.0).margin(0.4));
}

TEST_CASE("Erreur L2", "[convergence]") {
    verifier_convergence(
        second_membre_x,
        solution_exacte_x,
        { { 4, 1.0 },{ 2, 2.0 } }
    );
}

TEST_CASE("Erreur L2 Sinus 2D", "[convergence]") {
    verifier_convergence(
        second_membre_sinus,
        solution_exacte_sinus,
        { { 1, 0.0 },{ 2, 0.0 },{ 3, 0.0 },{ 4, 0.0 } }
    );
}


