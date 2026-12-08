#include "io/LecteurFichier.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {
// Espace de noms anonyme : ces fonctions ne sont visibles que dans ce
// fichier .cpp (équivalent d'une fonction « privée » au fichier).

// Supprime un éventuel '\r' final (fichiers créés sous Windows : fin de
// ligne « \r\n »). Sans cela, le dernier « 1\r » serait refusé.
void retirerRetourChariot(std::string& ligne) {
    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();
    }
}

bool estLigneVide(const std::string& ligne) {
    return ligne.find_first_not_of(" \t") == std::string::npos;
}

std::runtime_error erreur(const std::string& chemin, int numeroLigne,
                          const std::string& message) {
    return std::runtime_error(chemin + ", ligne " + std::to_string(numeroLigne) +
                              " : " + message);
}
}  // namespace

LecteurFichier::LecteurFichier(std::shared_ptr<const IVoisinage> voisinageChoisi)
    : voisinage(std::move(voisinageChoisi)) {
    if (!voisinage) {
        throw std::invalid_argument("LecteurFichier : aucun voisinage fourni");
    }
}

Grille LecteurFichier::lire(const std::string& chemin) const {
    // RAII : le fichier est fermé automatiquement à la fin de la fonction,
    // même si une exception est levée (destructeur de std::ifstream).
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }

    std::string ligne;
    int numeroLigne = 0;

    // --- 1. Première ligne non vide : les dimensions -----------------------
    bool enteteTrouvee = false;
    while (std::getline(fichier, ligne)) {
        ++numeroLigne;
        retirerRetourChariot(ligne);
        if (!estLigneVide(ligne)) {
            enteteTrouvee = true;
            break;
        }
    }
    if (!enteteTrouvee) {
        throw std::runtime_error(chemin + " : fichier vide");
    }

    std::istringstream entete(ligne);
    int nbLignes = 0;
    int nbColonnes = 0;
    std::string reste;
    // « entete >> reste » doit échouer : il ne doit rien y avoir d'autre.
    if (!(entete >> nbLignes >> nbColonnes) || (entete >> reste)) {
        throw erreur(chemin, numeroLigne,
                     "entete invalide, attendu « lignes colonnes » (deux entiers)");
    }
    if (nbLignes <= 0 || nbColonnes <= 0) {
        throw erreur(chemin, numeroLigne, "les dimensions doivent etre positives");
    }
    if (nbLignes > DIMENSION_MAX || nbColonnes > DIMENSION_MAX) {
        throw erreur(chemin, numeroLigne,
                     "dimensions trop grandes (maximum " +
                         std::to_string(DIMENSION_MAX) + ")");
    }

    Grille grille(nbColonnes, nbLignes, voisinage);

    // --- 2. La matrice, ligne par ligne ------------------------------------
    int y = 0;
    while (std::getline(fichier, ligne)) {
        ++numeroLigne;
        retirerRetourChariot(ligne);
        if (estLigneVide(ligne)) {
            continue;  // on tolère les lignes vides (ex. en fin de fichier)
        }
        if (y >= nbLignes) {
            throw erreur(chemin, numeroLigne,
                         "trop de lignes (" + std::to_string(nbLignes) +
                             " annoncees dans l'entete)");
        }

        std::istringstream flux(ligne);
        std::string valeur;
        int x = 0;
        // On lit des MOTS (et non des int) pour refuser « 2 », « 1.0 », « a »…
        while (flux >> valeur) {
            if (valeur != "0" && valeur != "1") {
                throw erreur(chemin, numeroLigne,
                             "valeur « " + valeur + " » invalide (0 ou 1 attendu)");
            }
            if (x >= nbColonnes) {
                throw erreur(chemin, numeroLigne,
                             "trop de valeurs (" + std::to_string(nbColonnes) +
                                 " attendues)");
            }
            grille.rendreVivante(x, y, valeur == "1");
            ++x;
        }
        if (x != nbColonnes) {
            throw erreur(chemin, numeroLigne,
                         std::to_string(x) + " valeurs au lieu de " +
                             std::to_string(nbColonnes));
        }
        ++y;
    }

    if (y != nbLignes) {
        throw std::runtime_error(chemin + " : " + std::to_string(y) +
                                 " lignes de grille au lieu de " +
                                 std::to_string(nbLignes));
    }
    return grille;  // pas de copie : déplacement / élision automatique (RVO)
}
