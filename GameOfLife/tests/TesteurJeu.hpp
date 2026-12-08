#ifndef TESTEUR_JEU_HPP
#define TESTEUR_JEU_HPP

#include <memory>

#include "domain/Grille.hpp"
#include "domain/IRegle.hpp"

/**
 * Famille 7 — Tests unitaires.
 *
 * Fonction de test demandée par l'énoncé, paramétrée par :
 *   - la grille attendue ;
 *   - un nombre d'itérations.
 * Elle part d'une grille initiale, fait tourner un Jeu n fois et compare
 * le résultat à la grille attendue.
 */
class TesteurJeu {
public:
    explicit TesteurJeu(std::shared_ptr<const IRegle> regleATester);

    bool verifier(const Grille& grilleInitiale,
                  const Grille& grilleAttendue,
                  int nbIterations) const;

private:
    std::shared_ptr<const IRegle> regle;
};

#endif
