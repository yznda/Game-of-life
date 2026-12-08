#include "domain/Grille.hpp"

#include <stdexcept>
#include <string>
#include <utility>

#include "domain/EtatMort.hpp"
#include "domain/EtatVivant.hpp"

Grille::Grille(int nbColonnes, int nbLignes,
               std::shared_ptr<const IVoisinage> voisinageChoisi)
    : largeur(nbColonnes),
      hauteur(nbLignes),
      // std::move : on « transfère » le shared_ptr reçu par valeur au lieu
      // de le copier (évite d'incrémenter puis décrémenter le compteur).
      voisinage(std::move(voisinageChoisi)) {
    // Robustesse : on refuse de construire un objet incohérent.
    if (largeur <= 0 || hauteur <= 0) {
        throw std::invalid_argument("Dimensions de grille invalides : " +
                                    std::to_string(hauteur) + " x " +
                                    std::to_string(largeur));
    }
    // Garde-fou contre un débordement d'entier et une grille démesurée.
    if (static_cast<long long>(largeur) * hauteur > CASES_MAX) {
        throw std::invalid_argument("Grille trop grande : " +
                                    std::to_string(hauteur) + " x " +
                                    std::to_string(largeur));
    }
    if (!voisinage) {
        throw std::invalid_argument("Grille : aucun voisinage fourni");
    }

    const int nbCases = largeur * hauteur;
    cellules.assign(nbCases, Cellule(false));

    // Pré-calcul des voisines de chaque case (une seule fois).
    indicesVoisines.resize(nbCases);
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            std::vector<int>& liste = indicesVoisines[indice(x, y)];
            for (const Coordonnees& c : voisinage->voisines(x, y, largeur, hauteur)) {
                liste.push_back(indice(c.x, c.y));
            }
        }
    }
}

int Grille::getLargeur() const { return largeur; }
int Grille::getHauteur() const { return hauteur; }

int Grille::indice(int x, int y) const {
    return y * largeur + x;
}

void Grille::verifierCoordonnees(int x, int y) const {
    if (x < 0 || x >= largeur || y < 0 || y >= hauteur) {
        throw std::out_of_range("Coordonnees hors grille : (" +
                                std::to_string(x) + ", " + std::to_string(y) + ")");
    }
}

bool Grille::estVivante(int x, int y) const {
    return getCellule(x, y).estVivante();
}

const Cellule& Grille::getCellule(int x, int y) const {
    verifierCoordonnees(x, y);
    return cellules[indice(x, y)];
}

void Grille::changerEtat(int x, int y, const EtatCellule& etat) {
    verifierCoordonnees(x, y);
    cellules[indice(x, y)].changerEtat(etat);
}

void Grille::rendreVivante(int x, int y, bool vivante) {
    if (vivante) {
        changerEtat(x, y, EtatVivant::instance());
    } else {
        changerEtat(x, y, EtatMort::instance());
    }
}

int Grille::compterVoisinesVivantes(int x, int y) const {
    verifierCoordonnees(x, y);
    int compteur = 0;
    for (int i : indicesVoisines[indice(x, y)]) {
        if (cellules[i].estVivante()) {
            ++compteur;
        }
    }
    return compteur;
}

bool Grille::estIdentique(const Grille& autre) const {
    if (largeur != autre.largeur || hauteur != autre.hauteur) {
        return false;
    }
    for (std::size_t i = 0; i < cellules.size(); ++i) {
        if (cellules[i].estVivante() != autre.cellules[i].estVivante()) {
            return false;
        }
    }
    return true;
}
