#include "gui/AfficheurGrille.hpp"

AfficheurGrille::AfficheurGrille(float tailleCelluleEnPixels)
    : tailleCellule(tailleCelluleEnPixels), sommets(sf::PrimitiveType::Triangles) {}

float AfficheurGrille::getTailleCellule() const {
    return tailleCellule;
}

void AfficheurGrille::afficher(sf::RenderWindow& fenetre, const Grille& grille) {
    const sf::Color fond(18, 18, 24);
    const sf::Color couleurVivante(80, 220, 120);

    // On laisse 1 pixel vide entre les cellules (effet de quadrillage,
    // comme dans l'exemple fourni) si les cellules sont assez grandes.
    const float marge = tailleCellule >= 4.f ? 1.f : 0.f;
    const float cote = tailleCellule - marge;

    sommets.clear();  // garde la mémoire déjà allouée : pas de réallocation
    for (int y = 0; y < grille.getHauteur(); ++y) {
        for (int x = 0; x < grille.getLargeur(); ++x) {
            if (!grille.estVivante(x, y)) {
                continue;
            }
            const float px = x * tailleCellule;
            const float py = y * tailleCellule;
            // Un carré = 2 triangles = 6 sommets. (SFML 3 a supprimé sf::Quads ;
            // les triangles fonctionnent à l'identique avec SFML 2 et SFML 3.)
            const sf::Vector2f hautGauche(px, py);
            const sf::Vector2f hautDroit(px + cote, py);
            const sf::Vector2f basDroit(px + cote, py + cote);
            const sf::Vector2f basGauche(px, py + cote);
            for (const sf::Vector2f& position :
                 {hautGauche, hautDroit, basDroit, hautGauche, basDroit, basGauche}) {
                sommets.append(sf::Vertex{position, couleurVivante});
            }
        }
    }

    fenetre.clear(fond);
    fenetre.draw(sommets);
    fenetre.display();
}
