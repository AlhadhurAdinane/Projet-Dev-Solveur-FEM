#pragma once
#include <array>
#include <string>
#include <vector>

// Maillage triangulaire 2D (elements P1) lu depuis un fichier Gmsh .msh (format 2.2).
struct Mesh {
    std::vector<std::array<double, 2>> noeuds;         // coordonnees (x, y) de chaque noeud
    std::vector<std::array<int, 3>>    triangles;      // 3 indices de noeuds par triangle (0-based)
    std::vector<std::array<int, 2>>    aretes;         // segments de bord : 2 indices de noeuds
    std::vector<int>                   tags_aretes;    // groupe physique de chaque arete

    // Indices des noeuds situes sur les aretes portant ce tag (sans doublons).
    std::vector<int> noeuds_du_tag(int tag) const;
};

// Lit un fichier .msh au format 2.2 ASCII. Leve std::runtime_error en cas de probleme.
Mesh lire_msh(const std::string& nom);
