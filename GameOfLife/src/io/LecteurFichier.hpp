#ifndef LECTEUR_FICHIER_HPP
#define LECTEUR_FICHIER_HPP

#include <memory>
#include <string>

#include "domain/Grille.hpp"
#include "domain/IVoisinage.hpp"

/**
 * Famille 5 — Fichiers : lecture du fichier d'entrée.
 *
 * Format attendu :
 *   ligne 1      : « lignes colonnes »
 *   lignes 2..   : une ligne de la grille par ligne de texte, valeurs 0 ou 1
 *                  séparées par des espaces.
 *
 * Responsabilité unique : transformer un fichier texte en Grille, et
 * refuser tout fichier incorrect avec un message précis (robustesse).
 * Toute erreur lève std::runtime_error.
 */
class LecteurFichier {
public:
    // Limite par dimension, pour refuser un fichier absurde (ex. 1e9 lignes)
    // avant d'essayer d'allouer la mémoire.
    static constexpr int DIMENSION_MAX = 2000;

    // La grille construite a besoin d'un voisinage : on le reçoit ici
    // (injection) pour que le lecteur ne dépende d'aucun voisinage concret.
    explicit LecteurFichier(std::shared_ptr<const IVoisinage> voisinageChoisi);

    Grille lire(const std::string& chemin) const;

private:
    std::shared_ptr<const IVoisinage> voisinage;
};

#endif
