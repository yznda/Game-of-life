#include "domain/VoisinageBorne.hpp"

std::vector<Coordonnees> VoisinageBorne::voisines(int x, int y,
                                                  int largeur,
                                                  int hauteur) const {
    std::vector<Coordonnees> resultat;
    resultat.reserve(8);  // au plus 8 voisines : une seule allocation

    // On parcourt le carré 3x3 centré sur (x, y)…
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) {
                continue;  // …sans compter la cellule elle-même
            }
            const int nx = x + dx;
            const int ny = y + dy;
            // On ignore les cases hors de la grille.
            if (nx >= 0 && nx < largeur && ny >= 0 && ny < hauteur) {
                resultat.push_back({nx, ny});
            }
        }
    }
    return resultat;
}
