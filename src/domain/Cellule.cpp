#include "domain/Cellule.hpp"

#include "domain/EtatMort.hpp"
#include "domain/EtatVivant.hpp"

// Délégation de constructeur (C++11) : Cellule() appelle Cellule(false).
Cellule::Cellule() : Cellule(false) {}

// Liste d'initialisation : l'attribut est initialisé directement,
// au lieu d'être construit puis affecté dans le corps du constructeur.
Cellule::Cellule(bool vivante)
    : etat(vivante ? static_cast<const EtatCellule*>(&EtatVivant::instance())
                   : static_cast<const EtatCellule*>(&EtatMort::instance())) {}

bool Cellule::estVivante() const {
    return etat->estVivante();  // appel polymorphe
}

void Cellule::changerEtat(const EtatCellule& nouvelEtat) {
    etat = &nouvelEtat;
}

const EtatCellule& Cellule::etatSuivant(int nbVoisinesVivantes,
                                        const IRegle& regle) const {
    // Appel virtuel : EtatVivant::etatSuivant ou EtatMort::etatSuivant
    // selon le type RÉEL de l'objet pointé, choisi à l'exécution.
    return etat->etatSuivant(nbVoisinesVivantes, regle);
}
