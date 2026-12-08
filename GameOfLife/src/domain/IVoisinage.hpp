#ifndef I_VOISINAGE_HPP
#define I_VOISINAGE_HPP

#include <vector>

/**
 * Petite structure de données (pas une classe métier) :
 * une position dans la grille. x = colonne, y = ligne.
 * Une struct suffit : elle n'a aucun comportement à protéger.
 */
struct Coordonnees {
    int x;
    int y;
};

/**
 * Famille 3 — Voisinage (interface).
 *
 * Répond à la question : « quelles sont les voisines de la case (x, y) ? ».
 * Sortir cette question de Grille permet d'ajouter la grille torique
 * (bonus) en écrivant une nouvelle classe fille, SANS modifier Grille
 * (principe Ouvert/Fermé).
 */
class IVoisinage {
public:
    virtual ~IVoisinage() = default;

    virtual std::vector<Coordonnees> voisines(int x, int y,
                                              int largeur,
                                              int hauteur) const = 0;
};

#endif
