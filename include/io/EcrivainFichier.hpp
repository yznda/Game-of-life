#ifndef ECRIVAIN_FICHIER_HPP
#define ECRIVAIN_FICHIER_HPP

#include "io/IEcrivain.hpp"

/**
 * Écrit une grille dans un fichier texte, au MÊME format que l'entrée.
 * Conséquence pratique : un fichier de sortie peut être relu par le
 * programme (et le test « aller-retour » le vérifie).
 * Lève std::runtime_error si le fichier ne peut pas être écrit.
 */
class EcrivainFichier final : public IEcrivain {
public:
    void ecrire(const Grille& grille, const std::string& chemin) const override;
};

#endif
