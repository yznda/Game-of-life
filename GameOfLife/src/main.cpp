// Point d'entrée : lit la ligne de commande, assemble l'application, la lance (détail : src/app/).
#include <iostream>
#include <stdexcept>
#include "app/Assembleur.hpp"
#include "app/LigneDeCommande.hpp"

int main(int argc, char* argv[]) {
    try {
        const Options options = LigneDeCommande::lire(argc, argv);
        Assembleur::creer(options)->lancer();  // appel polymorphe
        return 0;
    } catch (const std::invalid_argument& e) {  // erreur d'utilisation
        std::cerr << "Erreur : " << e.what() << "\n\n";
        LigneDeCommande::afficherUsage(argv[0]);
        return 1;
    } catch (const std::exception& e) {  // fichier invalide, dossier impossible…
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
}
