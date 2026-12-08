#ifndef CELLULE_HPP
#define CELLULE_HPP

class EtatCellule;
class IRegle;

/**
 * Famille 4 — Cœur métier : une cellule.
 *
 * Une cellule PORTE un état (vivant ou mort) et sait le faire évoluer
 * en déléguant à cet état. Elle ne connaît ni sa position ni ses voisines :
 * c'est la responsabilité de la Grille (principe de responsabilité unique).
 */
class Cellule {
public:
    // Constructeur par défaut : une cellule naît morte.
    Cellule();

    // explicit : interdit la conversion implicite bool -> Cellule
    // (sinon « Cellule c = true; » compilerait par accident).
    explicit Cellule(bool vivante);

    bool estVivante() const;

    // Remplace l'état courant par un autre (utilisé par Jeu::etape).
    void changerEtat(const EtatCellule& nouvelEtat);

    // Calcule l'état suivant SANS modifier la cellule (méthode const) :
    // on lit l'ancienne génération et on écrit dans une nouvelle grille.
    const EtatCellule& etatSuivant(int nbVoisinesVivantes,
                                   const IRegle& regle) const;

private:
    // Pointeur NON propriétaire vers l'état partagé (EtatVivant / EtatMort).
    // - pointeur et pas référence : une référence ne peut pas être
    //   réaffectée, or changerEtat() doit pouvoir changer d'état, et
    //   std::vector<Cellule> a besoin de cellules copiables / affectables ;
    // - pas de delete : la cellule ne possède pas l'état (objet unique global).
    const EtatCellule* etat;
};

#endif
