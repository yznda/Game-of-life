#include "domain/RegleConway.hpp"

bool RegleConway::naitElle(int nbVoisinesVivantes) const {
    return nbVoisinesVivantes == 3;
}

bool RegleConway::survitElle(int nbVoisinesVivantes) const {
    return nbVoisinesVivantes == 2 || nbVoisinesVivantes == 3;
}
