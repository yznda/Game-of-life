#ifndef I_ECRIVAIN_HPP
#define I_ECRIVAIN_HPP

#include <string>

class Grille;

/**
 * Famille 5 — Fichiers : écrire une grille « quelque part » (interface).
 *
 * ModeConsole dépend de cette abstraction et non de EcrivainFichier :
 * on peut donc écrire dans un autre format, ou utiliser un faux écrivain
 * qui n'écrit rien pendant des tests, sans modifier ModeConsole.
 */
class IEcrivain {
public:
    virtual ~IEcrivain() = default;

    virtual void ecrire(const Grille& grille, const std::string& chemin) const = 0;
};

#endif
