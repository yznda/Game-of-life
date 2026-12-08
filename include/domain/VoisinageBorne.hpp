#ifndef VOISINAGE_BORNE_HPP
#define VOISINAGE_BORNE_HPP

#include "domain/IVoisinage.hpp"

/**
 * Voisinage de l'énoncé : les 8 cases adjacentes, SANS déborder.
 * Une case de coin a donc 3 voisines, une case de bord 5, les autres 8.
 * (L'extérieur de la grille est considéré comme mort.)
 */
class VoisinageBorne final : public IVoisinage {
public:
    std::vector<Coordonnees> voisines(int x, int y,
                                      int largeur,
                                      int hauteur) const override;
};

#endif
