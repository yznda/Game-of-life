#ifndef VOISINAGE_TORIQUE_HPP
#define VOISINAGE_TORIQUE_HPP

#include "domain/IVoisinage.hpp"

/**
 * EXTENSION (bonus) — Grille torique.
 * Les bords se rejoignent : la colonne 0 est voisine de la colonne N-1,
 * la ligne 0 de la ligne M-1. Chaque cellule a toujours 8 voisines.
 *
 * Démonstration du principe Ouvert/Fermé : cette classe a été AJOUTÉE
 * sans modifier une seule ligne de Grille, Jeu ou des états.
 * Seul main() choisit de l'utiliser (option --torique).
 */
class VoisinageTorique final : public IVoisinage {
public:
    std::vector<Coordonnees> voisines(int x, int y,
                                      int largeur,
                                      int hauteur) const override;
};

#endif
