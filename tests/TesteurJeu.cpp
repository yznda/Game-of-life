#include "TesteurJeu.hpp"

#include <stdexcept>
#include <utility>

#include "domain/Jeu.hpp"

TesteurJeu::TesteurJeu(std::shared_ptr<const IRegle> regleATester)
    : regle(std::move(regleATester)) {
    if (!regle) {
        throw std::invalid_argument("TesteurJeu : aucune regle fournie");
    }
}

bool TesteurJeu::verifier(const Grille& grilleInitiale,
                          const Grille& grilleAttendue,
                          int nbIterations) const {
    // On copie la grille initiale : le test ne modifie jamais ses entrées.
    Jeu jeu(grilleInitiale, regle);

    // On appelle etape() exactement n fois (et non executer(), qui s'arrête
    // dès que l'automate est stable). Pour une grille stable le résultat est
    // de toute façon identique, mais le test reste fidèle à « n itérations ».
    for (int i = 0; i < nbIterations; ++i) {
        jeu.etape();
    }
    return jeu.getGrille().estIdentique(grilleAttendue);
}
