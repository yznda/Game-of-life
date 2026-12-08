#ifndef MODE_CONSOLE_HPP
#define MODE_CONSOLE_HPP

#include <filesystem>
#include <memory>

#include "IApplication.hpp"
#include "domain/Jeu.hpp"
#include "io/IEcrivain.hpp"

/**
 * Mode console : calcule au plus n itérations et écrit chacune dans un
 * fichier du dossier « <nom_du_fichier_dentree>_out ».
 *
 * - Jeu est POSSÉDÉ (composition) : stocké par valeur, détruit avec le mode.
 * - L'écrivain est FOURNI (agrégation) : on ne connaît que l'interface.
 */
class ModeConsole final : public IApplication {
public:
    ModeConsole(Jeu jeuACalculer,
                std::shared_ptr<const IEcrivain> ecrivainChoisi,
                std::filesystem::path dossierDeSortie,
                int nbIterationsMaximum);

    void lancer() override;

private:
    Jeu jeu;
    std::shared_ptr<const IEcrivain> ecrivain;
    std::filesystem::path dossierSortie;
    int nbIterationsMax;

    void supprimerAnciensResultats() const;
};

#endif
