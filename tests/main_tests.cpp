// Programme de tests unitaires : make test
//
// Volontairement SANS bibliothèque externe (pas de GoogleTest) : l'énoncé
// impose le C++ standard + STL. Chaque test est une fonction qui renvoie
// true (réussi) ou false (échoué). Une exception inattendue = échec.
//
// Ce programme est compilé SANS SFML : preuve que le cœur métier est
// totalement découplé de l'interface graphique.

#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "TesteurJeu.hpp"
#include "domain/EtatMort.hpp"
#include "domain/EtatVivant.hpp"
#include "domain/Grille.hpp"
#include "domain/Jeu.hpp"
#include "domain/RegleConway.hpp"
#include "domain/VoisinageBorne.hpp"
#include "domain/VoisinageTorique.hpp"
#include "io/EcrivainFichier.hpp"
#include "io/LecteurFichier.hpp"

namespace {

// Objets partagés par tous les tests (créés une fois).
const auto regle = std::make_shared<RegleConway>();
const auto borne = std::make_shared<VoisinageBorne>();
const auto torique = std::make_shared<VoisinageTorique>();
const TesteurJeu testeur(regle);

// Construit une grille à partir d'un dessin lisible :
//   '#' = vivante, '.' = morte. Toutes les lignes ont la même longueur.
Grille motif(const std::vector<std::string>& lignes,
             std::shared_ptr<const IVoisinage> voisinage = borne) {
    const int hauteur = static_cast<int>(lignes.size());
    const int largeur = static_cast<int>(lignes.at(0).size());
    Grille grille(largeur, hauteur, std::move(voisinage));
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            grille.rendreVivante(x, y, lignes.at(y).at(x) == '#');
        }
    }
    return grille;
}

// Écrit un fichier temporaire et renvoie son chemin.
std::string fichierTemporaire(const std::string& nom, const std::string& contenu) {
    const auto chemin = std::filesystem::temp_directory_path() / ("jdlv_test_" + nom);
    std::ofstream(chemin) << contenu;
    return chemin.string();
}

// Vrai si la lecture du contenu donné lève bien une std::runtime_error.
bool lectureRefusee(const std::string& nom, const std::string& contenu) {
    const LecteurFichier lecteur(borne);
    try {
        lecteur.lire(fichierTemporaire(nom, contenu));
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

// ---------------------------------------------------------------- règles
bool testRegleConway() {
    for (int n = 0; n <= 8; ++n) {
        if (regle->naitElle(n) != (n == 3)) return false;
        if (regle->survitElle(n) != (n == 2 || n == 3)) return false;
    }
    return true;
}

// ---------------------------------------------------------------- états
bool testPolymorphismeEtats() {
    // On manipule les états UNIQUEMENT via la classe mère.
    const EtatCellule& mort = EtatMort::instance();
    const EtatCellule& vivant = EtatVivant::instance();
    return !mort.estVivante() && vivant.estVivante() &&
           mort.etatSuivant(3, *regle).estVivante() &&     // naissance
           !mort.etatSuivant(2, *regle).estVivante() &&    // reste morte
           vivant.etatSuivant(2, *regle).estVivante() &&   // survie
           !vivant.etatSuivant(1, *regle).estVivante() &&  // isolement
           !vivant.etatSuivant(4, *regle).estVivante();    // surpopulation
}

bool testEtatsUniques() {
    // Poids-mouche : toujours le même objet, aucune allocation.
    return &EtatVivant::instance() == &EtatVivant::instance() &&
           &EtatMort::instance() == &EtatMort::instance();
}

// ---------------------------------------------------------------- grille
bool testComptageVoisines() {
    const Grille pleine = motif({"###", "###", "###"});
    const Grille pleineTore = motif({"####", "####", "####", "####"}, torique);
    return pleine.compterVoisinesVivantes(1, 1) == 8 &&   // centre
           pleine.compterVoisinesVivantes(0, 0) == 3 &&   // coin (borné)
           pleine.compterVoisinesVivantes(1, 0) == 5 &&   // bord (borné)
           pleineTore.compterVoisinesVivantes(0, 0) == 8; // coin (tore)
}

bool testGrilleInvalide() {
    try {
        Grille g(0, 5, borne);
        return false;
    } catch (const std::invalid_argument&) {
    }
    try {
        Grille g(5, 5, nullptr);
        return false;
    } catch (const std::invalid_argument&) {
    }
    try {
        motif({"..."}).estVivante(3, 0);
        return false;
    } catch (const std::out_of_range&) {
    }
    return true;
}

// ---------------------------------------------------------------- motifs
bool testBlocStable() {
    const Grille bloc = motif({"....", ".##.", ".##.", "...."});
    return testeur.verifier(bloc, bloc, 10);
}

bool testClignotant() {
    const Grille horizontal = motif({".....", ".....", ".###.", ".....", "....."});
    const Grille vertical = motif({".....", "..#..", "..#..", "..#..", "....."});
    return testeur.verifier(horizontal, vertical, 1) &&
           testeur.verifier(horizontal, horizontal, 2) &&
           testeur.verifier(horizontal, vertical, 7);
}

bool testPlaneur() {
    // Après 4 itérations, le planeur s'est déplacé d'une case en bas à droite.
    const Grille depart = motif({".#......", "..#.....", "###.....", "........",
                                 "........", "........", "........", "........"});
    const Grille apres4 = motif({"........", "..#.....", "...#....", ".###....",
                                 "........", "........", "........", "........"});
    return testeur.verifier(depart, apres4, 4);
}

// ---------------------------------------------------------------- cas limites
bool testGrilleVide() {
    const Grille vide = motif({".....", ".....", "....."});
    Jeu jeu(vide, regle);
    jeu.etape();
    return testeur.verifier(vide, vide, 5) && jeu.estStable();
}

bool testCelluleSeuleMeurt() {
    return testeur.verifier(motif({"#"}), motif({"."}), 1);
}

bool testBordureSansDebordement() {
    // Un « L » dans le coin devient un bloc. En grille bornée, rien
    // n'apparaît sur le bord opposé.
    const Grille coin = motif({"##...", "#....", ".....", ".....", "....."});
    const Grille bloc = motif({"##...", "##...", ".....", ".....", "....."});
    return testeur.verifier(coin, bloc, 1);
}

bool testToriqueClignotantSurLeBord() {
    // Clignotant à cheval sur les colonnes 4, 0 et 1 : il passe par le bord.
    const Grille avant = motif({".....", ".....", "##..#", ".....", "....."}, torique);
    const Grille apres = motif({".....", "#....", "#....", "#....", "....."}, torique);
    return testeur.verifier(avant, apres, 1);
}

bool testToriquePlaneurFaitLeTour() {
    // Sur un tore 6x6, le planeur avance d'une case en diagonale toutes les
    // 4 itérations : après 24 itérations il revient à sa position de départ.
    const Grille depart = motif({".#....", "..#...", "###...", "......",
                                 "......", "......"}, torique);
    return testeur.verifier(depart, depart, 24) &&
           !testeur.verifier(depart, depart, 4);
}

// ---------------------------------------------------------------- arrêt
bool testExecuterArretStabilite() {
    Jeu jeu(motif({"....", ".##.", ".##.", "...."}), regle);
    const int effectuees = jeu.executer(100);
    return effectuees == 1 && jeu.estStable();
}

bool testExecuterArretMaximum() {
    Jeu jeu(motif({".....", ".....", ".###.", ".....", "....."}), regle);
    int appels = 0;
    const int effectuees = jeu.executer(10, [&appels](const Grille&, int) { ++appels; });
    return effectuees == 10 && appels == 10 && !jeu.estStable() &&
           jeu.getNumeroIteration() == 10;
}

// ---------------------------------------------------------------- fichiers
bool testLectureExempleEnonce() {
    const std::string contenu =
        "5 10\n"
        "0 0 1 0 0 0 0 0 0 0\n"
        "0 0 0 1 0 0 0 0 0 0\n"
        "0 1 1 1 0 0 0 0 0 0\n"
        "0 0 0 0 0 0 0 0 0 0\n"
        "0 0 0 0 0 0 0 0 0 0\n";
    const Grille lue = LecteurFichier(borne).lire(fichierTemporaire("enonce.txt", contenu));
    const Grille attendue = motif({"..#.......", "...#......", ".###......",
                                   "..........", ".........."});
    return lue.getLargeur() == 10 && lue.getHauteur() == 5 && lue.estIdentique(attendue);
}

bool testLectureFinDeLigneWindows() {
    const Grille lue = LecteurFichier(borne).lire(
        fichierTemporaire("crlf.txt", "2 2\r\n1 0\r\n0 1\r\n"));
    return lue.estIdentique(motif({"#.", ".#"}));
}

bool testFichierAbsent() {
    try {
        LecteurFichier(borne).lire("/chemin/qui/n/existe/pas.txt");
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

bool testFormatsInvalides() {
    return lectureRefusee("vide.txt", "") &&
           lectureRefusee("entete_texte.txt", "cinq dix\n0 0\n") &&
           lectureRefusee("entete_incomplete.txt", "5\n0 0 0 0 0\n") &&
           lectureRefusee("entete_trop.txt", "1 2 3\n0 0\n") &&
           lectureRefusee("dimension_negative.txt", "-2 2\n0 0\n0 0\n") &&
           lectureRefusee("dimension_nulle.txt", "0 3\n") &&
           lectureRefusee("trop_grand.txt", "999999 999999\n") &&
           lectureRefusee("valeur_2.txt", "2 2\n0 2\n0 0\n") &&
           lectureRefusee("valeur_texte.txt", "2 2\n0 a\n0 0\n") &&
           lectureRefusee("ligne_courte.txt", "2 3\n0 0\n0 0 0\n") &&
           lectureRefusee("ligne_longue.txt", "2 2\n0 0 0\n0 0\n") &&
           lectureRefusee("lignes_manquantes.txt", "3 2\n0 0\n0 0\n") &&
           lectureRefusee("lignes_en_trop.txt", "1 2\n0 0\n1 1\n");
}

bool testAllerRetourEcriture() {
    const Grille originale = motif({".#.", "..#", "###", "..."});
    const std::string chemin =
        (std::filesystem::temp_directory_path() / "jdlv_test_ecriture.txt").string();
    EcrivainFichier().ecrire(originale, chemin);
    return LecteurFichier(borne).lire(chemin).estIdentique(originale);
}

}  // namespace

int main() {
    // Tableau de (nom, fonction). std::function accepte n'importe quelle
    // fonction de signature bool().
    const std::vector<std::pair<std::string, std::function<bool()>>> tests = {
        {"Regle de Conway (B3/S23)", testRegleConway},
        {"Polymorphisme des etats", testPolymorphismeEtats},
        {"Etats uniques (poids-mouche)", testEtatsUniques},
        {"Comptage des voisines (borne et tore)", testComptageVoisines},
        {"Grille invalide refusee", testGrilleInvalide},
        {"Motif stable : bloc", testBlocStable},
        {"Oscillateur : clignotant", testClignotant},
        {"Vaisseau : planeur", testPlaneur},
        {"Cas limite : grille vide", testGrilleVide},
        {"Cas limite : cellule seule", testCelluleSeuleMeurt},
        {"Cas limite : bordure sans debordement", testBordureSansDebordement},
        {"Bonus tore : clignotant sur le bord", testToriqueClignotantSurLeBord},
        {"Bonus tore : planeur qui fait le tour", testToriquePlaneurFaitLeTour},
        {"executer() s'arrete a la stabilite", testExecuterArretStabilite},
        {"executer() s'arrete au maximum", testExecuterArretMaximum},
        {"Lecture de l'exemple de l'enonce", testLectureExempleEnonce},
        {"Lecture d'un fichier Windows (CRLF)", testLectureFinDeLigneWindows},
        {"Erreur : fichier absent", testFichierAbsent},
        {"Erreur : formats invalides (13 cas)", testFormatsInvalides},
        {"Ecriture puis relecture identique", testAllerRetourEcriture},
    };

    int reussis = 0;
    for (const auto& [nom, test] : tests) {  // liaison structurée (C++17)
        bool ok = false;
        try {
            ok = test();
        } catch (const std::exception& e) {
            std::cout << "  (exception inattendue : " << e.what() << ")\n";
        }
        std::cout << (ok ? "[ OK ]    " : "[ ECHEC ] ") << nom << '\n';
        if (ok) ++reussis;
    }

    const int total = static_cast<int>(tests.size());
    std::cout << '\n' << reussis << " / " << total << " tests reussis\n";
    return reussis == total ? 0 : 1;  // code de retour exploitable par un script
}
