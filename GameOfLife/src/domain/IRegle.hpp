#ifndef I_REGLE_HPP
#define I_REGLE_HPP

/**
 * Famille 2 — Règles de calcul (interface).
 *
 * Hiérarchie INDÉPENDANTE des états, comme l'exige l'énoncé :
 *   - l'état dit CE QU'EST la cellule (vivante / morte) ;
 *   - la règle dit SELON QUELLE LOI elle évolue.
 * On peut ainsi changer la loi (HighLife, Day & Night…) en ajoutant
 * une classe fille, sans toucher aux états ni au jeu.
 *
 * Le préfixe « I » signale une interface : uniquement des méthodes
 * virtuelles pures et un destructeur virtuel, aucune donnée.
 */
class IRegle {
public:
    virtual ~IRegle() = default;

    // Une cellule MORTE devient-elle vivante avec n voisines vivantes ?
    virtual bool naitElle(int nbVoisinesVivantes) const = 0;

    // Une cellule VIVANTE le reste-t-elle avec n voisines vivantes ?
    virtual bool survitElle(int nbVoisinesVivantes) const = 0;
};

#endif
