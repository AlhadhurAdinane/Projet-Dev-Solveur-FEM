#include "exporter.hpp"

#include <fstream>
#include <iomanip>
#include <locale>
#include <stdexcept>

using namespace std;

void exporter_pos(const Mesh& m, const Eigen::VectorXd& u, const string& fichier) {
    if (u.size() != static_cast<Eigen::Index>(m.noeuds.size())) {
        throw runtime_error("Taille de la solution incompatible avec le maillage");
    }

    ofstream sortie(fichier);
    if (!sortie) {
        throw runtime_error("Impossible d'ouvrir le fichier : " + fichier);
    }

    sortie.imbue(locale::classic());
    sortie << setprecision(17);
    sortie << "View \"Temperature\" {\n";

    for (const auto& t : m.triangles) {
        const auto& a = m.noeuds[t[0]];
        const auto& b = m.noeuds[t[1]];
        const auto& c = m.noeuds[t[2]];

        // ST : triangle avec une valeur scalaire à chaque sommet
        sortie << "ST(" << a[0] << ',' << a[1] << ",0,"
            << b[0] << ',' << b[1] << ",0,"
            << c[0] << ',' << c[1] << ",0){"
            << u(t[0]) << ',' << u(t[1]) << ',' << u(t[2]) << "};\n";
    }

    sortie << "};\n";
    sortie.close();

    if (!sortie) {
        throw runtime_error("Impossible d'ecrire le fichier : " + fichier);
    }
}



void exporter_maillage(const Mesh& m, const string& prefixe) {
    ofstream triangles(prefixe + "_triangles.dat");
    ofstream bord(prefixe + "_bord.dat");

    if (!triangles || !bord) {
        throw runtime_error("Impossible d'ouvrir les fichiers du maillage");
    }

    triangles.imbue(locale::classic());
    bord.imbue(locale::classic());
    triangles << setprecision(17);
    bord << setprecision(17);

    for (const auto& t : m.triangles) {
        for (int i = 0; i < 4; ++i) {
            const auto& p = m.noeuds[t[i % 3]];
            triangles << p[0] << ' ' << p[1] << '\n';
        }
        triangles << '\n';
    }

    for (const auto& a : m.aretes) {
        for (int i : a) {
            const auto& p = m.noeuds[i];
            bord << p[0] << ' ' << p[1] << '\n';
        }
        bord << '\n';
    }

    triangles.close();
    bord.close();

    if (!triangles || !bord) {
        throw runtime_error("Impossible d'ecrire les fichiers du maillage");
    }
}

void exporter_solution(const Mesh& m, const Eigen::VectorXd& u, const string& fichier) {
    if (u.size() != static_cast<Eigen::Index>(m.noeuds.size())) {
        throw runtime_error("Taille de la solution incompatible avec le maillage");
    }

    ofstream sortie(fichier);
    if (!sortie) {
        throw runtime_error("Impossible d'ouvrir le fichier : " + fichier);
    }

    sortie.imbue(locale::classic());
    sortie << setprecision(17);

    for (Eigen::Index i = 0; i < u.size(); ++i) {
        const auto& p = m.noeuds[i];
        sortie << p[0] << ' ' << p[1] << ' ' << u(i) << '\n';
    }

    sortie.close();
    if (!sortie) {
        throw runtime_error("Impossible d'ecrire le fichier : " + fichier);
    }
}

