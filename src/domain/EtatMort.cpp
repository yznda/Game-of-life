#include "domain/EtatMort.hpp"

#include "domain/EtatVivant.hpp"
#include "domain/IRegle.hpp"

const EtatMort& EtatMort::instance() {
    static const EtatMort unique;
    return unique;
}

bool EtatMort::estVivante() const {
    return false;
}

const EtatCellule& EtatMort::etatSuivant(int nbVoisinesVivantes,
                                         const IRegle& regle) const {
    if (regle.naitElle(nbVoisinesVivantes)) {
        return EtatVivant::instance();   // naît
    }
    return *this;                        // reste morte
}
