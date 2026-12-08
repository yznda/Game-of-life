#include "app/Assembleur.hpp"

#include <filesystem>
#include <iostream>
#include <string>

#include "app/LigneDeCommande.hpp"
#include "console/ModeConsole.hpp"
#include "domain/Jeu.hpp"
#include "domain/RegleConway.hpp"
#include "domain/VoisinageBorne.hpp"
#include "domain/VoisinageTorique.hpp"
#include "gui/ModeGraphique.hpp"
#include "io/EcrivainFichier.hpp"
#include "io/LecteurFichier.hpp"

namespace {

// « examples/glider.txt » -> « examples/glider_out »
std::filesystem::path dossierDeSortie(const std::string& cheminEntree) {
    const std::filesystem::path chemin(cheminEntree);
    return chemin.parent_path() / (chemin.stem().string() + "_out");
}

// Fabrique : crée le bon mode, renvoyé sous forme d'abstraction.
std::unique_ptr<IApplication> creerApplication(const Options& options, Jeu jeu) {
    if (options.mode == Mode::Console) {
        const int n = options.nbIterations > 0 ? options.nbIterations
                                               : ITERATIONS_CONSOLE_PAR_DEFAUT;
        return std::make_unique<ModeConsole>(std::move(jeu),
                                             std::make_shared<EcrivainFichier>(),
                                             dossierDeSortie(options.cheminFichier), n);
    }
    return std::make_unique<ModeGraphique>(std::move(jeu), options.nbIterations);
}

}  // namespace

std::unique_ptr<IApplication> Assembleur::creer(Options options) {
    // 1. Choix des implémentations concrètes.
    std::shared_ptr<const IVoisinage> voisinage;
    if (options.torique) {
        voisinage = std::make_shared<VoisinageTorique>();
    } else {
        voisinage = std::make_shared<VoisinageBorne>();
    }
    auto regle = std::make_shared<RegleConway>();

    // 2. Lecture du fichier (avant de demander le mode : on signale
    //    tout de suite un fichier absent ou invalide).
    Grille grille = LecteurFichier(voisinage).lire(options.cheminFichier);
    std::cout << "Grille chargee : " << grille.getHauteur() << " lignes x "
              << grille.getLargeur() << " colonnes"
              << (options.torique ? " (torique)" : "") << '\n';

    // 3. Choix du mode puis assemblage.
    if (options.mode == Mode::NonChoisi) {
        options.mode = LigneDeCommande::demanderMode();
    }
    Jeu jeu(std::move(grille), regle);
    return creerApplication(options, std::move(jeu));
}
