#include "domain/VoisinageTorique.hpp"

std::vector<Coordonnees> VoisinageTorique::voisines(int x, int y,
                                                    int largeur,
                                                    int hauteur) const {
    std::vector<Coordonnees> resultat;
    resultat.reserve(8);

    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            // « + largeur » avant le modulo : en C++, (-1) % 10 vaut -1 et
            // non 9. On ajoute donc la largeur pour rester positif.
            const int nx = (x + dx + largeur) % largeur;
            const int ny = (y + dy + hauteur) % hauteur;
            resultat.push_back({nx, ny});
        }
    }
    // Remarque : sur une grille de 1 ou 2 cases de large, une même voisine
    // peut apparaître plusieurs fois. C'est le comportement mathématique
    // attendu d'un tore (la cellule « se voit » par plusieurs côtés).
    return resultat;
}
