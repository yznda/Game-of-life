#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include <string>

// Mode de fonctionnement choisi par l'utilisateur.
enum class Mode { NonChoisi, Console, Graphique };

// Options lues sur la ligne de commande.
struct Options {
    std::string cheminFichier;
    Mode mode = Mode::NonChoisi;
    int nbIterations = -1;  // -1 = valeur par défaut du mode
    bool torique = false;
};

constexpr int ITERATIONS_CONSOLE_PAR_DEFAUT = 100;

#endif
