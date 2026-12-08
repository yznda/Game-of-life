#include "domain/Jeu.hpp"

#include <stdexcept>
#include <utility>

#include "domain/EtatCellule.hpp"

Jeu::Jeu(Grille grilleInitiale, std::shared_ptr<const IRegle> regleChoisie)
    : grille(std::move(grilleInitiale)),
      grilleSuivante(grille),          // copie UNIQUE, faite une seule fois
      regle(std::move(regleChoisie)),
      numeroIteration(0),
      stable(false) {
    if (!regle) {
        throw std::invalid_argument("Jeu : aucune regle fournie");
    }
}

void Jeu::etape() {
    bool aChange = false;

    // RÈGLE D'OR : on LIT uniquement « grille » (génération t) et on ÉCRIT
    // uniquement dans « grilleSuivante » (génération t+1). Si l'on modifiait
    // la grille en place, les cellules déjà mises à jour fausseraient le
    // comptage des voisines de celles qui restent à traiter.
    for (int y = 0; y < grille.getHauteur(); ++y) {
        for (int x = 0; x < grille.getLargeur(); ++x) {
            const int voisines = grille.compterVoisinesVivantes(x, y);
            const EtatCellule& suivant =
                grille.getCellule(x, y).etatSuivant(voisines, *regle);

            grilleSuivante.changerEtat(x, y, suivant);

            if (suivant.estVivante() != grille.estVivante(x, y)) {
                aChange = true;
            }
        }
    }

    // Échange des deux grilles : la nouvelle génération devient la courante.
    // std::swap utilise les déplacements des vector : coût constant, aucune
    // copie de cellules, aucune allocation.
    std::swap(grille, grilleSuivante);

    ++numeroIteration;
    stable = !aChange;
}

int Jeu::executer(int nbIterationsMax, const Observateur& apresChaqueEtape) {
    int effectuees = 0;
    // Deux conditions d'arrêt de l'énoncé : nombre maximal atteint,
    // ou automate qui n'évolue plus.
    while (effectuees < nbIterationsMax && !stable) {
        etape();
        ++effectuees;
        if (apresChaqueEtape) {          // un std::function vide vaut false
            apresChaqueEtape(grille, numeroIteration);
        }
    }
    return effectuees;
}

bool Jeu::estStable() const { return stable; }
int Jeu::getNumeroIteration() const { return numeroIteration; }
const Grille& Jeu::getGrille() const { return grille; }
