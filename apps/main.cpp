#include <iostream>
#include "mesh.hpp"

int main() {
    Mesh m = lire_msh("mesh.msh");
    std::cout << m.noeuds.size() << " noeuds, "
              << m.triangles.size() << " triangles, "
              << m.aretes.size() << " aretes de bord\n";
    for (int tag : {1, 2, 3, 4})
        std::cout << "tag " << tag << " : " << m.noeuds_du_tag(tag).size() << " noeuds\n";
}
