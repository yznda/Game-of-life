#ifndef LIGNE_DE_COMMANDE_HPP
#define LIGNE_DE_COMMANDE_HPP

#include "app/Options.hpp"

/**
 * Tout ce qui concerne l'utilisateur en ligne de commande :
 *   ./main <fichier> [--mode console|graphique] [--iterations N] [--torique]
 * Les erreurs d'utilisation lèvent std::invalid_argument.
 */
class LigneDeCommande {
public:
    // Analyse les arguments de main().
    static Options lire(int argc, char* argv[]);

    // Affiche l'aide sur la sortie d'erreur.
    static void afficherUsage(const char* nomProgramme);

    // Choix interactif du mode (quand --mode n'a pas été donné).
    static Mode demanderMode();
};

#endif
