#ifndef GRILLE_HPP
#define GRILLE_HPP

#include <memory>
#include <vector>

#include "domain/Cellule.hpp"
#include "domain/IVoisinage.hpp"

class EtatCellule;

/**
 * Famille 4 — Cœur métier : la grille.
 *
 * Responsabilité unique : la GÉOMÉTRIE.
 *   - dimensions, stockage et accès aux cellules ;
 *   - comptage des voisines vivantes ;
 *   - comparaison avec une autre grille.
 * Elle ne lit ni n'écrit de fichier, ne dessine rien et ne connaît pas
 * la règle du jeu.
 */
class Grille {
public:
    // Toutes les cellules sont créées mortes.
    // Le voisinage est FOURNI de l'extérieur (injection de dépendance) :
    // Grille dépend de l'abstraction IVoisinage, jamais d'une classe concrète.
    // Lève std::invalid_argument si les dimensions ou le voisinage sont invalides.
    Grille(int nbColonnes, int nbLignes,
           std::shared_ptr<const IVoisinage> voisinageChoisi);

    // Limite de sécurité (4 millions de cases) : au-delà, la mémoire
    // nécessaire deviendrait déraisonnable pour ce programme.
    static constexpr long long CASES_MAX = 4'000'000;

    int getLargeur() const;
    int getHauteur() const;

    bool estVivante(int x, int y) const;
    void changerEtat(int x, int y, const EtatCellule& etat);
    void rendreVivante(int x, int y, bool vivante);  // raccourci pratique

    const Cellule& getCellule(int x, int y) const;

    int compterVoisinesVivantes(int x, int y) const;

    // Vrai si même taille et même état pour chaque cellule.
    bool estIdentique(const Grille& autre) const;

    // Pas de destructeur, de constructeur de copie ni d'opérateur
    // d'affectation écrits à la main : les attributs (vector, shared_ptr,
    // int) savent déjà se copier, se déplacer et se détruire correctement.
    // C'est la « règle du zéro ».

private:
    int largeur;   // nombre de colonnes (x)
    int hauteur;   // nombre de lignes   (y)

    // Stockage « à plat » (1 seul vector au lieu d'un vector de vectors) :
    // mémoire contiguë = meilleur usage du cache processeur, une seule
    // allocation. La case (x, y) est à l'indice y * largeur + x.
    std::vector<Cellule> cellules;

    // Partagé (agrégation) : plusieurs grilles peuvent utiliser le même
    // voisinage, et la grille ne le détruit pas tant qu'un autre l'utilise.
    std::shared_ptr<const IVoisinage> voisinage;

    // Cache : pour chaque case, les indices de ses voisines.
    // Calculé UNE fois dans le constructeur, puis réutilisé à chaque
    // itération -> aucun appel virtuel ni allocation dans la boucle de calcul.
    std::vector<std::vector<int>> indicesVoisines;

    int indice(int x, int y) const;
    void verifierCoordonnees(int x, int y) const;
};

#endif
