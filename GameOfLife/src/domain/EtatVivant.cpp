#include "domain/EtatVivant.hpp"

#include "domain/EtatMort.hpp"
#include "domain/IRegle.hpp"

const EtatVivant& EtatVivant::instance() {
    // Variable locale statique : construite une seule fois, au premier appel.
    static const EtatVivant unique;
    return unique;
}

bool EtatVivant::estVivante() const {
    return true;
}

const EtatCellule& EtatVivant::etatSuivant(int nbVoisinesVivantes,
                                           const IRegle& regle) const {
    // L'état ne connaît PAS la loi (2 ou 3 voisines) : il délègue à la règle.
    // Changer de règle (HighLife, etc.) ne modifie donc pas cette classe.
    if (regle.survitElle(nbVoisinesVivantes)) {
        return *this;                    // reste vivante
    }
    return EtatMort::instance();         // meurt
}
