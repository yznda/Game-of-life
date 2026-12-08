#ifndef I_APPLICATION_HPP
#define I_APPLICATION_HPP

/**
 * Famille 6 — Les modes de fonctionnement (interface).
 *
 * main() ne manipule qu'un IApplication et appelle lancer() :
 * il ne sait pas s'il lance la console ou la fenêtre SFML.
 * Ajouter un mode = ajouter une classe fille, sans modifier les autres.
 */
class IApplication {
public:
    virtual ~IApplication() = default;

    virtual void lancer() = 0;
};

#endif
