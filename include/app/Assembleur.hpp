#ifndef ASSEMBLEUR_HPP
#define ASSEMBLEUR_HPP

#include <memory>

#include "IApplication.hpp"
#include "app/Options.hpp"

/**
 * « Racine de composition » : le SEUL endroit du programme qui connaît les
 * classes concrètes (RegleConway, VoisinageBorne, EcrivainFichier,
 * ModeConsole, ModeGraphique). Il les crée, les branche entre elles, puis
 * ne renvoie qu'un IApplication : l'appelant ignore le mode réel.
 */
class Assembleur {
public:
    // Lit le fichier, choisit règle / voisinage / mode, et construit l'application.
    static std::unique_ptr<IApplication> creer(Options options);
};

#endif
