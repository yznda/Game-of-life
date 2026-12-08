#ifndef ETAT_CELLULE_HPP
#define ETAT_CELLULE_HPP

// Déclaration anticipée : on a seulement besoin de savoir que IRegle existe
// (on la manipule par référence), pas de connaître son contenu.
// Cela évite d'inclure IRegle.hpp ici et réduit le couplage entre fichiers.
class IRegle;

/**
 * Famille 1 — États des cellules (classe mère abstraite).
 *
 * Un état sait :
 *   1. s'il est vivant ou non (estVivante) ;
 *   2. quel sera l'état suivant, en fonction du nombre de voisines vivantes
 *      et de la règle du jeu (etatSuivant).
 *
 * Grâce au polymorphisme, le code appelant n'écrit jamais
 * « if (cellule vivante) ... else ... » : il appelle etatSuivant()
 * et c'est la classe fille réelle (EtatVivant ou EtatMort) qui répond.
 */
class EtatCellule {
public:
    // Destructeur virtuel : indispensable dès qu'une classe est faite pour
    // être dérivée. Sans lui, détruire un objet fille via un pointeur vers
    // la mère serait un comportement indéfini.
    virtual ~EtatCellule() = default;

    // Méthode virtuelle pure (= 0) : pas d'implémentation ici,
    // chaque fille DOIT la redéfinir. EtatCellule est donc abstraite.
    virtual bool estVivante() const = 0;

    // Renvoie une RÉFÉRENCE vers l'état suivant (pas un nouvel objet) :
    // les états sont des objets uniques partagés (voir EtatVivant/EtatMort),
    // donc aucune allocation mémoire n'a lieu à chaque itération.
    virtual const EtatCellule& etatSuivant(int nbVoisinesVivantes,
                                           const IRegle& regle) const = 0;

protected:
    // Constructeur protégé : on ne peut pas créer un EtatCellule « tout seul »,
    // seules les classes filles peuvent l'appeler.
    EtatCellule() = default;

public:
    // Copie interdite : un état est un objet unique (on ne le duplique pas).
    EtatCellule(const EtatCellule&) = delete;
    EtatCellule& operator=(const EtatCellule&) = delete;
};

#endif
