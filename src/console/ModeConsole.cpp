#include "console/ModeConsole.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

ModeConsole::ModeConsole(Jeu jeuACalculer,
                         std::shared_ptr<const IEcrivain> ecrivainChoisi,
                         std::filesystem::path dossierDeSortie,
                         int nbIterationsMaximum)
    : jeu(std::move(jeuACalculer)),
      ecrivain(std::move(ecrivainChoisi)),
      dossierSortie(std::move(dossierDeSortie)),
      nbIterationsMax(nbIterationsMaximum) {
    if (!ecrivain) {
        throw std::invalid_argument("ModeConsole : aucun ecrivain fourni");
    }
    if (nbIterationsMax <= 0) {
        throw std::invalid_argument("ModeConsole : le nombre d'iterations doit etre positif");
    }
}

void ModeConsole::supprimerAnciensResultats() const {
    // Si le programme a déjà tourné avec plus d'itérations, d'anciens
    // fichiers resteraient et fausseraient la correction. On supprime donc
    // UNIQUEMENT nos propres fichiers « iteration_*.txt » (jamais le reste).
    for (const auto& entree : std::filesystem::directory_iterator(dossierSortie)) {
        const std::string nom = entree.path().filename().string();
        if (entree.is_regular_file() && nom.rfind("iteration_", 0) == 0 &&
            entree.path().extension() == ".txt") {
            std::filesystem::remove(entree.path());
        }
    }
}

void ModeConsole::lancer() {
    // Crée le dossier (et ses parents) s'il n'existe pas ; ne fait rien
    // s'il existe déjà. Lève une exception en cas d'échec (droits…).
    std::filesystem::create_directories(dossierSortie);
    supprimerAnciensResultats();

    std::cout << "Mode console : " << nbIterationsMax
              << " iterations maximum, sortie dans " << dossierSortie.string()
              << '\n';

    // Lambda passée à Jeu::executer : appelée après CHAQUE étape.
    // [this] : la lambda capture l'objet courant pour accéder à ecrivain
    // et dossierSortie.
    const int effectuees = jeu.executer(
        nbIterationsMax, [this](const Grille& grille, int numero) {
            std::ostringstream nom;
            // iteration_0001.txt, iteration_0002.txt… : le zéro devant permet
            // un tri alphabétique dans le bon ordre.
            nom << "iteration_" << std::setw(4) << std::setfill('0') << numero
                << ".txt";
            ecrivain->ecrire(grille, (dossierSortie / nom.str()).string());
        });

    std::cout << effectuees << " iteration(s) ecrite(s).\n";
    if (jeu.estStable()) {
        std::cout << "Arret : l'automate n'evolue plus (stable a l'iteration "
                  << jeu.getNumeroIteration() << ").\n";
    } else {
        std::cout << "Arret : nombre maximal d'iterations atteint.\n";
    }
}
