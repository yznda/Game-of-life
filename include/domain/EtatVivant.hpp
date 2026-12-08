#ifndef ETAT_VIVANT_HPP
#define ETAT_VIVANT_HPP

#include "domain/EtatCellule.hpp"

/**
 * État « vivant ».
 * Une cellule vivante survit si la règle l'autorise, sinon elle meurt.
 *
 * Il n'existe qu'UN SEUL objet EtatVivant dans tout le programme
 * (obtenu par instance()). Toutes les cellules vivantes pointent vers lui.
 * C'est le patron de conception « Poids-mouche » (Flyweight) : l'état n'a
 * aucune donnée propre, il est donc inutile d'en créer un par cellule.
 */
class EtatVivant final : public EtatCellule {
public:
    // Accès à l'unique instance (créée au premier appel, détruite à la fin
    // du programme). En C++11 et plus, cette initialisation est thread-safe.
    static const EtatVivant& instance();

    bool estVivante() const override;
    const EtatCellule& etatSuivant(int nbVoisinesVivantes,
                                   const IRegle& regle) const override;

private:
    // Constructeur privé : personne d'autre que instance() ne peut créer
    // un EtatVivant. On garantit ainsi l'unicité.
    EtatVivant() = default;
};

#endif
