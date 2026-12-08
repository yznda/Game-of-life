#include "app/LigneDeCommande.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

// Conversion stricte texte -> entier positif : refuse « 12abc », « -3 »…
int lireEntierPositif(const std::string& texte) {
    std::size_t lus = 0;
    int valeur = 0;
    try {
        valeur = std::stoi(texte, &lus);
    } catch (const std::exception&) {
        throw std::invalid_argument("nombre invalide : " + texte);
    }
    if (lus != texte.size() || valeur <= 0) {
        throw std::invalid_argument("nombre entier positif attendu : " + texte);
    }
    return valeur;
}

}  // namespace

Options LigneDeCommande::lire(int argc, char* argv[]) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument == "--mode" || argument == "--iterations") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("valeur manquante apres " + argument);
            }
            const std::string valeur = argv[++i];
            if (argument == "--iterations") {
                options.nbIterations = lireEntierPositif(valeur);
            } else if (valeur == "console") {
                options.mode = Mode::Console;
            } else if (valeur == "graphique") {
                options.mode = Mode::Graphique;
            } else {
                throw std::invalid_argument("mode inconnu : " + valeur);
            }
        } else if (argument == "--torique") {
            options.torique = true;
        } else if (!argument.empty() && argument[0] == '-') {
            throw std::invalid_argument("option inconnue : " + argument);
        } else if (options.cheminFichier.empty()) {
            options.cheminFichier = argument;
        } else {
            throw std::invalid_argument("un seul fichier attendu");
        }
    }
    if (options.cheminFichier.empty()) {
        throw std::invalid_argument("chemin du fichier manquant");
    }
    return options;
}

void LigneDeCommande::afficherUsage(const char* nomProgramme) {
    std::cerr << "Usage : " << nomProgramme
              << " <fichier> [--mode console|graphique] [--iterations N] [--torique]\n"
              << "  --mode        console : ecrit chaque iteration dans <fichier>_out/\n"
              << "                graphique : affiche la simulation (SFML)\n"
              << "  --iterations  nombre maximal d'iterations (console : "
              << ITERATIONS_CONSOLE_PAR_DEFAUT << " par defaut, graphique : illimite)\n"
              << "  --torique     bords relies (extension bonus)\n";
}

Mode LigneDeCommande::demanderMode() {
    std::string reponse;
    while (true) {
        std::cout << "Choisissez le mode : [1] console  [2] graphique > " << std::flush;
        if (!std::getline(std::cin, reponse)) {
            throw std::runtime_error("aucun mode choisi (entree fermee)");
        }
        if (reponse == "1" || reponse == "console") return Mode::Console;
        if (reponse == "2" || reponse == "graphique") return Mode::Graphique;
        std::cout << "Reponse invalide.\n";
    }
}
