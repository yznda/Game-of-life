#ifndef REGLE_CONWAY_HPP
#define REGLE_CONWAY_HPP

#include "domain/IRegle.hpp"

/**
 * Règle classique de Conway (notée B3/S23) :
 *   - naissance (Born)   : exactement 3 voisines vivantes ;
 *   - survie  (Survive)  : 2 ou 3 voisines vivantes.
 */
class RegleConway final : public IRegle {
public:
    bool naitElle(int nbVoisinesVivantes) const override;
    bool survitElle(int nbVoisinesVivantes) const override;
};

#endif
