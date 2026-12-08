#ifndef MODE_GRAPHIQUE_HPP
#define MODE_GRAPHIQUE_HPP

#include <SFML/Graphics.hpp>

#include "IApplication.hpp"
#include "domain/Jeu.hpp"
#include "gui/AfficheurGrille.hpp"

/**
 * Mode graphique (SFML) : ouvre une fenêtre, lance la simulation dès le
 * démarrage et laisse l'utilisateur régler la vitesse au clavier.
 *
 * Touches :
 *   Haut / +     : plus rapide (durée entre deux itérations divisée par 2)
 *   Bas  / -     : plus lent   (durée multipliée par 2)
 *   Espace       : pause / reprise
 *   N            : une seule itération (pratique en pause)
 *   Échap        : quitter
 *
 * Composition : le mode POSSÈDE son Jeu et son AfficheurGrille.
 */
class ModeGraphique final : public IApplication {
public:
    // nbIterationsMaximum <= 0 signifie « pas de limite ».
    ModeGraphique(Jeu jeuAAfficher, int nbIterationsMaximum);

    void lancer() override;

private:
    Jeu jeu;
    AfficheurGrille afficheur;
    sf::Time dureeEntreIterations;
    int nbIterationsMax;
    bool enPause;

    // Bornes de la durée réglable au clavier.
    static const sf::Time DUREE_MIN;
    static const sf::Time DUREE_MAX;

    void gererClavier(sf::RenderWindow& fenetre, sf::Keyboard::Key touche);
    bool peutAvancer() const;
    void mettreAJourTitre(sf::RenderWindow& fenetre) const;

    // Calcule une taille de cellule pour que la fenêtre tienne à l'écran.
    static float calculerTailleCellule(const Grille& grille);
};

#endif
