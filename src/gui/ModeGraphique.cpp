#include "gui/ModeGraphique.hpp"

#include <algorithm>
#include <optional>
#include <string>
#include <utility>

const sf::Time ModeGraphique::DUREE_MIN = sf::milliseconds(10);
const sf::Time ModeGraphique::DUREE_MAX = sf::milliseconds(2000);

ModeGraphique::ModeGraphique(Jeu jeuAAfficher, int nbIterationsMaximum)
    : jeu(std::move(jeuAAfficher)),
      // « jeu » est déjà construit ici : les attributs sont initialisés dans
      // l'ordre de leur DÉCLARATION dans le .hpp (jeu avant afficheur).
      afficheur(calculerTailleCellule(jeu.getGrille())),
      dureeEntreIterations(sf::milliseconds(100)),  // valeur de l'exemple fourni
      nbIterationsMax(nbIterationsMaximum),
      enPause(false) {}

float ModeGraphique::calculerTailleCellule(const Grille& grille) {
    // On vise une fenêtre d'environ 800 px de côté au maximum,
    // avec des cellules entre 2 et 40 px.
    const int plusGrandCote = std::max(grille.getLargeur(), grille.getHauteur());
    const int taille = std::clamp(800 / plusGrandCote, 2, 40);
    return static_cast<float>(taille);
}

bool ModeGraphique::peutAvancer() const {
    const bool limiteAtteinte =
        nbIterationsMax > 0 && jeu.getNumeroIteration() >= nbIterationsMax;
    return !jeu.estStable() && !limiteAtteinte;
}

void ModeGraphique::lancer() {
    const Grille& grille = jeu.getGrille();
    const float taille = afficheur.getTailleCellule();
    const auto largeurPx = static_cast<unsigned int>(grille.getLargeur() * taille);
    const auto hauteurPx = static_cast<unsigned int>(grille.getHauteur() * taille);

    // Fenêtre non redimensionnable : la taille des cellules reste cohérente.
    #if SFML_VERSION_MAJOR >= 3
    const sf::VideoMode modeVideo({largeurPx, hauteurPx});
#else
    const sf::VideoMode modeVideo(largeurPx, hauteurPx);
#endif
    sf::RenderWindow fenetre(modeVideo, "Jeu de la vie",
                             sf::Style::Titlebar | sf::Style::Close);
    fenetre.setFramerateLimit(60);  // inutile de redessiner plus de 60 fois/s

    // Horloge plutôt que sf::sleep (utilisé dans l'exemple) : la fenêtre
    // continue à traiter les événements (clavier, fermeture) pendant
    // l'attente, elle reste donc réactive même avec une durée de 2 s.
    sf::Clock horloge;
    mettreAJourTitre(fenetre);

    // Boucle principale : tant que la fenêtre est ouverte.
    while (fenetre.isOpen()) {
        // 1. Événements (le code compile avec SFML 2 ET SFML 3 : l'API des
        //    événements a changé dans la version 3).
#if SFML_VERSION_MAJOR >= 3
        while (const std::optional<sf::Event> evenement = fenetre.pollEvent()) {
            if (evenement->is<sf::Event::Closed>()) {
                fenetre.close();
            } else if (const auto* clavier = evenement->getIf<sf::Event::KeyPressed>()) {
                gererClavier(fenetre, clavier->code);
            }
        }
#else
        sf::Event evenement;
        while (fenetre.pollEvent(evenement)) {
            if (evenement.type == sf::Event::Closed) {
                fenetre.close();
            } else if (evenement.type == sf::Event::KeyPressed) {
                gererClavier(fenetre, evenement.key.code);
            }
        }
#endif

        // 2. Logique : une itération si la durée choisie est écoulée.
        if (!enPause && peutAvancer() &&
            horloge.getElapsedTime() >= dureeEntreIterations) {
            jeu.etape();
            horloge.restart();
            mettreAJourTitre(fenetre);
        }

        // 3. Affichage.
        afficheur.afficher(fenetre, jeu.getGrille());
    }
}

void ModeGraphique::gererClavier(sf::RenderWindow& fenetre, sf::Keyboard::Key touche) {
    switch (touche) {
        case sf::Keyboard::Key::Up:
        case sf::Keyboard::Key::Add:
            dureeEntreIterations = std::max(DUREE_MIN, dureeEntreIterations / 2.f);
            break;
        case sf::Keyboard::Key::Down:
        case sf::Keyboard::Key::Subtract:
            dureeEntreIterations = std::min(DUREE_MAX, dureeEntreIterations * 2.f);
            break;
        case sf::Keyboard::Key::Space:
            enPause = !enPause;
            break;
        case sf::Keyboard::Key::N:
            if (peutAvancer()) {
                jeu.etape();
            }
            break;
        case sf::Keyboard::Key::Escape:
            fenetre.close();
            return;
        default:
            return;  // touche sans effet : rien à mettre à jour
    }
    mettreAJourTitre(fenetre);
}

void ModeGraphique::mettreAJourTitre(sf::RenderWindow& fenetre) const {
    // Les informations sont affichées dans le titre de la fenêtre : cela
    // évite de dépendre d'un fichier de police (.ttf) pour écrire du texte.
    std::string titre = "Jeu de la vie | iteration " +
                        std::to_string(jeu.getNumeroIteration()) + " | " +
                        std::to_string(dureeEntreIterations.asMilliseconds()) +
                        " ms";
    if (jeu.estStable()) {
        titre += " | STABLE";
    } else if (!peutAvancer()) {
        titre += " | FIN (limite atteinte)";
    } else if (enPause) {
        titre += " | PAUSE";
    }
    titre += " | Haut/Bas: vitesse  Espace: pause  N: pas a pas  Echap: quitter";
    fenetre.setTitle(titre);
}
