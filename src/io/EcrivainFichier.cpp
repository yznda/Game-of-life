#include "io/EcrivainFichier.hpp"

#include <fstream>
#include <stdexcept>

#include "domain/Grille.hpp"

void EcrivainFichier::ecrire(const Grille& grille, const std::string& chemin) const {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ecrire le fichier : " + chemin);
    }

    // Même format que l'entrée : « lignes colonnes » puis la matrice.
    fichier << grille.getHauteur() << ' ' << grille.getLargeur() << '\n';
    for (int y = 0; y < grille.getHauteur(); ++y) {
        for (int x = 0; x < grille.getLargeur(); ++x) {
            if (x > 0) {
                fichier << ' ';
            }
            fichier << (grille.estVivante(x, y) ? '1' : '0');
        }
        fichier << '\n';  // '\n' plutôt que std::endl : endl vide le tampon
                          // à chaque ligne, ce qui ralentit l'écriture.
    }

    if (!fichier) {  // disque plein, droits insuffisants…
        throw std::runtime_error("Erreur pendant l'ecriture de : " + chemin);
    }
}
