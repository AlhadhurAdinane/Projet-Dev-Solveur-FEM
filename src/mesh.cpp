
#include "mesh.hpp"

#include <fstream>
#include <stdexcept>

// Fonctions privees a ce fichier (static)

static void lire_noeuds(std::ifstream& f, Mesh& m) {
    int n;
    f >> n;
    m.noeuds.resize(n);
    for (int i = 0; i < n; ++i) {
        int id;
        double x, y, z;
        f >> id >> x >> y >> z;
        if (id < 1 || id > n)
            throw std::runtime_error("numero de noeud inattendu dans le .msh");
        m.noeuds[id - 1] = {x, y};
    }
}

static void lire_elements(std::ifstream& f, Mesh& m) {
    int ne;
    f >> ne;
    std::string reste;
    for (int i = 0; i < ne; ++i) {
        int id, type, ntags;
        f >> id >> type >> ntags;

        std::vector<int> tags(ntags);
        for (auto& t : tags) f >> t;
        int tag = (ntags > 0) ? tags[0] : 0;   // 1er tag = groupe physique

        if (type == 1) {                        // segment de bord
            int a, b;
            f >> a >> b;
            m.aretes.push_back({a - 1, b - 1});
            m.tags_aretes.push_back(tag);
        } else if (type == 2) {                 // triangle P1
            int a, b, c;
            f >> a >> b >> c;
            m.triangles.push_back({a - 1, b - 1, c - 1});
        } else {
            std::getline(f, reste);             // autre type (point...) : on ignore la ligne
        }
    }
}

Mesh lire_msh(const std::string& nom) {
    std::ifstream f(nom);
    if (!f) throw std::runtime_error("fichier introuvable : " + nom);

    Mesh m;
    std::string ligne;
    while (std::getline(f, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();   // fichiers Windows

        if (ligne == "$MeshFormat") {
            double version;
            f >> version;
            if (version >= 3.0)
                throw std::runtime_error(
                    "format .msh non supporte (version >= 3) : utiliser -format msh2");
        } else if (ligne == "$Nodes") {
            lire_noeuds(f, m);
        } else if (ligne == "$Elements") {
            lire_elements(f, m);
        }
    }

    if (m.noeuds.empty() || m.triangles.empty())
        throw std::runtime_error(
            "maillage vide : verifier les Physical Groups dans le .geo");
    return m;
}

std::vector<int> Mesh::noeuds_du_tag(int tag) const {
    std::vector<bool> deja_vu(noeuds.size(), false);
    std::vector<int> resultat;
    for (std::size_t k = 0; k < aretes.size(); ++k) {
        if (tags_aretes[k] != tag) continue;
        for (int i : aretes[k]) {
            if (!deja_vu[i]) {
                deja_vu[i] = true;
                resultat.push_back(i);
            }
        }
    }
    return resultat;
}
