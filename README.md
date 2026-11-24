# Game-of-life

@startuml JeuDeLaVie_Projet_FR
skinparam classAttributeIconSize 0
skinparam shadowing false

' ---------- Hiérarchie des états ----------
abstract class EtatCellule {
  + virtual estVivante() = 0
  + virtual etatSuivant(nbVoisinesVivantes, regle) = 0
  + virtual ~EtatCellule()
}
class EtatVivant {
  + estVivante() override
  + etatSuivant(nbVoisinesVivantes, regle) override
}
class EtatMort {
  + estVivante() override
  + etatSuivant(nbVoisinesVivantes, regle) override
}

' ---------- Hiérarchie des règles (indépendante) ----------
abstract class IRegle {
  + virtual naitElle(nbVoisinesVivantes) = 0
  + virtual survitElle(nbVoisinesVivantes) = 0
  + virtual ~IRegle()
}
class RegleConway {
  + naitElle(nbVoisinesVivantes) override
  + survitElle(nbVoisinesVivantes) override
}

' ---------- Logique métier (sans SFML) ----------
class Cellule {
  - etat
  + estVivante()
  + changerEtat(etat)
  + etatSuivant(nbVoisinesVivantes, regle)
}
class Grille {
  - largeur
  - hauteur
  - cellules
  + compterVoisinesVivantes(x, y)
  + estIdentique(autreGrille)
}
class Jeu {
  - grille
  - regle
  - numeroIteration
  + etape()
  + executer(nbIterationsMax)
  + estStable()
}

' ---------- Fichiers ----------
class LecteurFichier {
  + lire(chemin)
}
class EcrivainFichier {
  + ecrire(grille, chemin)
}

' ---------- Les deux modes ----------
abstract class IApplication {
  + virtual lancer() = 0
  + virtual ~IApplication()
}
class ModeConsole {
  - jeu
  - ecrivain
  + lancer() override
}
class ModeGraphique {
  - jeu
  - afficheur
  - dureeEntreIterations
  + lancer() override
  - gererClavier()
}
class AfficheurGrille {
  + afficher(fenetre, grille)
}

' ---------- Tests unitaires ----------
class TesteurJeu {
  + verifier(grilleInitiale, grilleAttendue, nbIterations)
}

' ---------- Héritage ----------
EtatCellule <|-- EtatVivant
EtatCellule <|-- EtatMort
IRegle <|-- RegleConway
IApplication <|-- ModeConsole
IApplication <|-- ModeGraphique

' ---------- Associations ----------
Cellule --> EtatCellule
EtatCellule ..> IRegle
Grille "1" *-- "n" Cellule
Jeu *-- Grille
Jeu o-- IRegle

LecteurFichier ..> Grille
ModeConsole *-- Jeu
ModeConsole --> EcrivainFichier
ModeGraphique *-- Jeu
ModeGraphique *-- AfficheurGrille
AfficheurGrille ..> Grille
EcrivainFichier ..> Grille
TesteurJeu ..> Jeu

@enduml
