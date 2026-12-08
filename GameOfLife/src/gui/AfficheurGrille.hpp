#ifndef AFFICHEUR_GRILLE_HPP
#define AFFICHEUR_GRILLE_HPP

#include <SFML/Graphics.hpp>

#include "domain/Grille.hpp"

/**
 * Famille 6 — Affichage : dessine une grille dans une fenêtre SFML.
 *
 * Lecture seule : reçoit la grille par référence CONSTANTE, ne la modifie
 * jamais et ne contient aucune règle du jeu. C'est la frontière entre la
 * partie visuelle (SFML) et la logique métier.
 */
class AfficheurGrille {
public:
    explicit AfficheurGrille(float tailleCelluleEnPixels);

    void afficher(sf::RenderWindow& fenetre, const Grille& grille);

    float getTailleCellule() const;

private:
    float tailleCellule;

    // Tableau de sommets réutilisé d'une image à l'autre : toutes les
    // cellules vivantes sont envoyées à la carte graphique en UN SEUL appel
    // draw(), au lieu d'un draw() par cellule comme dans l'exemple fourni.
    sf::VertexArray sommets;
};

#endif
