#ifndef JEU_HPP
#define JEU_HPP

#include <functional>
#include <memory>

#include "domain/Grille.hpp"
#include "domain/IRegle.hpp"

/**
 * Famille 4 — Cœur métier : le déroulement d'une partie.
 *
 * Responsabilité unique : faire avancer le temps.
 *   - etape()     : passe de l'itération t à t+1 ;
 *   - executer(n) : répète jusqu'à n fois, s'arrête si l'automate est stable ;
 *   - estStable() : vrai si la dernière étape n'a rien changé.
 *
 * Jeu ne sait pas écrire de fichier ni dessiner : il est utilisé à
 * l'identique par le mode console, le mode graphique et les tests.
 */
class Jeu {
public:
    // Fonction appelée après chaque étape par executer() : (grille, numéro).
    // Permet au mode console d'écrire un fichier à chaque itération sans
    // que Jeu sache ce qu'est un fichier (découplage).
    using Observateur = std::function<void(const Grille&, int)>;

    // grilleInitiale est reçue PAR VALEUR puis déplacée (std::move) :
    // l'appelant peut nous la donner sans copie s'il n'en a plus besoin.
    // La règle est injectée sous forme d'abstraction (IRegle).
    Jeu(Grille grilleInitiale, std::shared_ptr<const IRegle> regleChoisie);

    void etape();

    // Renvoie le nombre d'itérations réellement effectuées.
    int executer(int nbIterationsMax, const Observateur& apresChaqueEtape = nullptr);

    bool estStable() const;
    int getNumeroIteration() const;
    const Grille& getGrille() const;

private:
    Grille grille;           // génération courante (t)
    Grille grilleSuivante;   // tampon où l'on calcule t+1 (double tampon)
    std::shared_ptr<const IRegle> regle;
    int numeroIteration;
    bool stable;
};

#endif
