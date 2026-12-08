#ifndef ETAT_MORT_HPP
#define ETAT_MORT_HPP

#include "domain/EtatCellule.hpp"

/**
 * État « mort ».
 * Une cellule morte naît si la règle l'autorise, sinon elle reste morte.
 * Même principe d'objet unique partagé que EtatVivant.
 */
class EtatMort final : public EtatCellule {
public:
    static const EtatMort& instance();

    bool estVivante() const override;
    const EtatCellule& etatSuivant(int nbVoisinesVivantes,
                                   const IRegle& regle) const override;

private:
    EtatMort() = default;
};

#endif
