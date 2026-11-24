# Jeu de la vie : diagramme de classes et justification SOLID

Ce document contient le diagramme de classes du projet (en PlantUML, à coller dans draw.io), l'explication de chaque classe, et la démonstration que la conception respecte les principes SOLID et les contraintes de l'énoncé.

## Sommaire

1. [Diagramme de classes](#1-diagramme-de-classes)
2. [Légende](#2-légende)
3. [Les classes une par une](#3-les-classes-une-par-une)
4. [Qui hérite de qui](#4-qui-hérite-de-qui)
5. [Respect des principes SOLID](#5-respect-des-principes-solid)
6. [Respect des contraintes de l'énoncé](#6-respect-des-contraintes-de-lénoncé)
7. [Extensions (bonus) : où elles s'ajoutent](#7-extensions-bonus--où-elles-sajoutent)
8. [Points de vigilance à l'implémentation](#8-points-de-vigilance-à-limplémentation)

---

## 1. Diagramme de classes

Pour l'utiliser dans draw.io : **Arrange (Organiser) → Insert (Insérer) → Advanced (Avancé) → PlantUML**, puis coller le code ci-dessous. Une connexion internet est nécessaire, et le résultat est une image.

```plantuml
@startuml JeuDeLaVie_SOLID_FR
skinparam classAttributeIconSize 0
skinparam shadowing false

' ============ Hiérarchie des états (polymorphisme) ============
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

' ============ Hiérarchie des règles (indépendante) ============
abstract class IRegle {
  + virtual naitElle(nbVoisinesVivantes) = 0
  + virtual survitElle(nbVoisinesVivantes) = 0
  + virtual ~IRegle()
}
class RegleConway {
  + naitElle(nbVoisinesVivantes) override
  + survitElle(nbVoisinesVivantes) override
}

' ============ Hiérarchie du voisinage ============
abstract class IVoisinage {
  + virtual voisines(x, y, largeur, hauteur) = 0
  + virtual ~IVoisinage()
}
class VoisinageBorne {
  + voisines(x, y, largeur, hauteur) override
}

' ============ Logique métier (sans SFML) ============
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
  - voisinage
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

' ============ Fichiers ============
class LecteurFichier {
  + lire(chemin)
}
abstract class IEcrivain {
  + virtual ecrire(grille, chemin) = 0
  + virtual ~IEcrivain()
}
class EcrivainFichier {
  + ecrire(grille, chemin) override
}

' ============ Les deux modes ============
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

' ============ Tests unitaires ============
class TesteurJeu {
  + verifier(grilleInitiale, grilleAttendue, nbIterations)
}

' ============ Héritage ============
EtatCellule <|-- EtatVivant
EtatCellule <|-- EtatMort
IRegle <|-- RegleConway
IVoisinage <|-- VoisinageBorne
IEcrivain <|-- EcrivainFichier
IApplication <|-- ModeConsole
IApplication <|-- ModeGraphique

' ============ Associations ============
Cellule --> EtatCellule
EtatCellule ..> IRegle
Grille "1" *-- "n" Cellule
Grille o-- IVoisinage
Jeu *-- Grille
Jeu o-- IRegle

ModeConsole *-- Jeu
ModeConsole o-- IEcrivain
ModeGraphique *-- Jeu
ModeGraphique *-- AfficheurGrille
AfficheurGrille ..> Grille
LecteurFichier ..> Grille
EcrivainFichier ..> Grille
TesteurJeu ..> Jeu

note right of LecteurFichier
  Appelé par main() : lit le fichier,
  construit la grille puis le jeu,
  et choisit le mode à lancer.
end note

@enduml
```

---

## 2. Légende

| Symbole | Signification |
|---|---|
| `+` | Public |
| `-` | Privé |
| `virtual ... = 0` | Méthode virtuelle pure : pas de corps dans la classe mère, les filles doivent la redéfinir. La classe est alors abstraite. |
| `override` | Méthode redéfinie dans une classe fille |
| `virtual ~Classe()` | Destructeur virtuel, nécessaire pour supprimer un objet via un pointeur vers la classe mère |
| `<\|--` | Héritage (la flèche pointe vers la mère) |
| `*--` | Composition : le tout possède les parties, qui disparaissent avec lui |
| `o--` | Agrégation : l'objet est fourni de l'extérieur et peut être remplacé |
| `-->` | Association (utilise) |
| `..>` | Dépendance (utilise ponctuellement) |
| Pastille **A** | Classe abstraite |
| Pastille **C** | Classe concrète |

Tous les attributs sont privés (encapsulation) et toutes les méthodes sont publiques, sauf `gererClavier()` qui est interne à `ModeGraphique`.

---

## 3. Les classes une par une

### Famille 1 : les états des cellules

| Classe | Rôle | Hérite de |
|---|---|---|
| `EtatCellule` | Classe abstraite : dit si l'état est vivant et calcule l'état suivant | aucune (mère) |
| `EtatVivant` | État d'une cellule vivante : elle survit si la règle le permet, sinon devient morte | `EtatCellule` |
| `EtatMort` | État d'une cellule morte : elle naît si la règle le permet, sinon reste morte | `EtatCellule` |

L'état connaît son propre comportement. Il n'y a donc pas de `if (cellule.vivante)` dans le code : on appelle `etat->etatSuivant(...)` et le polymorphisme choisit la bonne version à l'exécution.

### Famille 2 : les règles de calcul

| Classe | Rôle | Hérite de |
|---|---|---|
| `IRegle` | Classe abstraite : `naitElle(n)` et `survitElle(n)` | aucune (mère) |
| `RegleConway` | Naissance à exactement 3 voisines vivantes, survie à 2 ou 3 | `IRegle` |

Les règles sont séparées des états : l'état dit **ce qu'est** la cellule, la règle dit **selon quelle loi** elle évolue. Changer la loi ne touche donc pas aux états.

### Famille 3 : le voisinage

| Classe | Rôle | Hérite de |
|---|---|---|
| `IVoisinage` | Classe abstraite : donne les coordonnées des voisines d'une cellule | aucune (mère) |
| `VoisinageBorne` | Les 8 cellules adjacentes, sans les bords de la grille | `IVoisinage` |

### Famille 4 : le cœur métier

| Classe | Rôle | Hérite de |
|---|---|---|
| `Cellule` | Contient un état (`etat`) et le fait évoluer | aucune |
| `Grille` | Contient les dimensions, les cellules et le voisinage. Compte les voisines vivantes, compare deux grilles | aucune |
| `Jeu` | Possède la grille et la règle. Avance d'une itération (`etape`), répète (`executer`), détecte la stabilité (`estStable`) | aucune |

### Famille 5 : les fichiers

| Classe | Rôle | Hérite de |
|---|---|---|
| `LecteurFichier` | Lit le fichier d'entrée (taille, puis matrice de 0 et 1) et construit la grille. Gère les erreurs de format. | aucune |
| `IEcrivain` | Classe abstraite : écrire une grille quelque part | aucune (mère) |
| `EcrivainFichier` | Écrit une grille dans un fichier, au même format que l'entrée | `IEcrivain` |

### Famille 6 : les deux modes et l'affichage

| Classe | Rôle | Hérite de |
|---|---|---|
| `IApplication` | Classe abstraite : `lancer()` | aucune (mère) |
| `ModeConsole` | Exécute les `n` itérations et écrit chaque état dans le dossier `<nom_du_fichier_dentree>_out` | `IApplication` |
| `ModeGraphique` | Ouvre la fenêtre SFML, lance la simulation, gère le clavier et la durée entre itérations | `IApplication` |
| `AfficheurGrille` | Dessine une grille avec SFML, en lecture seule | aucune |

### Famille 7 : les tests

| Classe | Rôle | Hérite de |
|---|---|---|
| `TesteurJeu` | `verifier(grilleInitiale, grilleAttendue, nbIterations)` : lance le jeu `n` fois et compare à la grille attendue | aucune |

Une simple fonction libre suffirait aussi, l'énoncé demande « une ou plusieurs fonctions de tests ».

---

## 4. Qui hérite de qui

| Classe mère (abstraite) | Classes filles |
|---|---|
| `EtatCellule` | `EtatVivant`, `EtatMort` |
| `IRegle` | `RegleConway` |
| `IVoisinage` | `VoisinageBorne` |
| `IEcrivain` | `EcrivainFichier` |
| `IApplication` | `ModeConsole`, `ModeGraphique` |

Les classes `Cellule`, `Grille`, `Jeu`, `LecteurFichier`, `AfficheurGrille` et `TesteurJeu` n'ont pas de classe mère : elles utilisent les hiérarchies ci-dessus par association ou composition.

---

## 5. Respect des principes SOLID

### S : responsabilité unique (*Single Responsibility*)

> Une classe ne doit avoir qu'une seule raison de changer.

| Classe | Son unique responsabilité | Ce qui la ferait changer |
|---|---|---|
| `Cellule` | Porter un état | La façon de stocker l'état |
| `Grille` | La géométrie : dimensions, accès aux cellules, comptage des voisines | La structure de la grille |
| `Jeu` | Le déroulement : itérations et condition d'arrêt | La logique d'une partie |
| `LecteurFichier` | Lire le format d'entrée | Le format du fichier |
| `EcrivainFichier` | Écrire le format de sortie | Le format de sortie |
| `AfficheurGrille` | Dessiner la grille | L'apparence |
| `ModeGraphique` | Fenêtre, événements, rythme | L'interface utilisateur |

**Choix lié :** `Grille` ne lit ni n'écrit de fichiers, sinon elle aurait trois raisons de changer (la logique, le format d'entrée, le format de sortie).

### O : ouvert à l'extension, fermé à la modification (*Open/Closed*)

> On ajoute des comportements en ajoutant des classes, sans modifier celles qui existent.

| Besoin futur | Ce qu'on ajoute | Ce qu'on ne modifie pas |
|---|---|---|
| Nouvelle règle (par exemple HighLife) | Une fille de `IRegle` | `Jeu`, `Cellule`, états |
| Grille torique (bonus) | `VoisinageTorique`, fille de `IVoisinage` | `Grille` |
| Cellules obstacles (bonus) | `EtatObstacle`, fille de `EtatCellule` | `Grille`, `Jeu`, règles |
| Nouveau mode (par exemple un mode « tests ») | Une fille de `IApplication` | Le cœur métier |
| Écriture dans un autre format | Une fille de `IEcrivain` | `ModeConsole` |

**Choix lié :** c'est pour cela que le voisinage est une hiérarchie (`IVoisinage`). Sans elle, `Grille` aurait le voisinage écrit en dur et le bonus torique obligerait à la modifier.

### L : substitution de Liskov (*Liskov Substitution*)

> Une classe fille doit pouvoir remplacer sa mère partout, sans surprise.

- `EtatVivant` et `EtatMort` peuvent être utilisées partout où on attend un `EtatCellule`.
- `RegleConway` peut remplacer n'importe quel `IRegle` dans `Jeu`.
- `ModeConsole` et `ModeGraphique` sont interchangeables pour `main()`, qui appelle simplement `lancer()`.

**Condition à respecter dans le code :** une fille ne doit pas affaiblir le contrat de la mère (pas d'exception inattendue, pas de méthode laissée vide ou inutilisable).

### I : ségrégation des interfaces (*Interface Segregation*)

> Mieux vaut plusieurs interfaces courtes qu'une grande interface.

| Interface | Nombre de méthodes (hors destructeur) |
|---|---|
| `EtatCellule` | 2 |
| `IRegle` | 2 |
| `IVoisinage` | 1 |
| `IEcrivain` | 1 |
| `IApplication` | 1 |

Chaque classe fille n'implémente que ce dont elle a besoin : aucune méthode vide ou inutile à redéfinir.

### D : inversion de dépendance (*Dependency Inversion*)

> Les classes de haut niveau dépendent d'abstractions, pas de classes concrètes.

| Classe de haut niveau | Dépend de (abstraction) | Et pas de (concret) |
|---|---|---|
| `Jeu` | `IRegle` | `RegleConway` |
| `EtatVivant`, `EtatMort` | `IRegle` | `RegleConway` |
| `Grille` | `IVoisinage` | `VoisinageBorne` |
| `ModeConsole` | `IEcrivain` | `EcrivainFichier` |
| `main()` | `IApplication` | `ModeConsole`, `ModeGraphique` |

**Conséquence :** les classes concrètes ne sont choisies et créées qu'à un seul endroit (le `main()`), qui assemble les objets. Cela permet aussi de tester avec de faux objets (par exemple un écrivain qui n'écrit rien).

---

## 6. Respect des contraintes de l'énoncé

| Contrainte de l'énoncé | Où dans le diagramme |
|---|---|
| Le jeu, la grille et les cellules en classes | `Jeu`, `Grille`, `Cellule` |
| État des cellules en hiérarchie, avec polymorphisme d'héritage | `EtatCellule` ← `EtatVivant`, `EtatMort` |
| Règles dans une hiérarchie indépendante, redéfinissable | `IRegle` ← `RegleConway` |
| Séparation de la partie visuelle et de la logique métier | Seules `ModeGraphique` et `AfficheurGrille` utilisent SFML |
| Lecture du fichier d'entrée (taille, puis matrice de 0 et 1) | `LecteurFichier` |
| Mode console : une sortie par itération dans `<nom_du_fichier_dentree>_out` | `ModeConsole` + `IEcrivain` / `EcrivainFichier` |
| Mode graphique avec durée entre itérations contrôlable | `ModeGraphique` (`dureeEntreIterations`, `gererClavier()`) |
| Arrêt quand l'automate n'évolue plus, ou après un nombre fixé d'itérations | `Jeu.estStable()` et `Jeu.executer(nbIterationsMax)` |
| Tests unitaires paramétrés par la grille attendue et un nombre d'itérations | `TesteurJeu.verifier(...)` |
| Diagramme de classes | Ce document |
| Respect de SOLID | Section 5 |

---

## 7. Extensions (bonus) : où elles s'ajoutent

| Bonus | Ajout nécessaire | Classes existantes modifiées |
|---|---|---|
| Grille torique | `VoisinageTorique` (fille de `IVoisinage`) | Aucune, seulement le choix fait dans `main()` |
| Cellules obstacles | `EtatObstacle` (fille de `EtatCellule`), dont `etatSuivant` renvoie toujours lui-même | Aucune |
| Constructions pré-programmées | Une hiérarchie `Motif` (par exemple `Planeur`, `Clignotant`) et un traitement des touches dans `ModeGraphique` | `ModeGraphique` uniquement |
| Parallélisation | Calcul des lignes de la génération suivante sur plusieurs threads | `Jeu.etape()` uniquement |

Le fonctionnement de base reste intact, comme l'exige l'énoncé pour les extensions.

---

## 8. Points de vigilance à l'implémentation

Un diagramme seul ne prouve pas SOLID : le respect final dépend du code. Points à surveiller :

1. **Liskov** : les filles doivent respecter le contrat de leur mère. Aucune fille ne doit lever une exception ou ne rien faire là où la mère promet un résultat.
2. **Inversion de dépendance** : `Jeu`, `Grille` et `ModeConsole` doivent recevoir leurs dépendances (règle, voisinage, écrivain) par leur constructeur, sous forme de pointeur ou de référence vers l'abstraction. Si un `new RegleConway` apparaît à l'intérieur de `Jeu`, le principe D est cassé.
3. **Destructeurs virtuels** : obligatoires dans `EtatCellule`, `IRegle`, `IVoisinage`, `IEcrivain` et `IApplication`.
4. **Calcul de la génération suivante** : lire l'ancienne grille et écrire dans une nouvelle, jamais en place, sinon les cellules déjà mises à jour faussent le comptage des voisines.
5. **`ModeGraphique`** est la classe la plus chargée (fenêtre, boucle, clavier, rythme). Si elle grossit trop, on peut en extraire la gestion du clavier dans une classe dédiée.
6. **Couplage des deux états** : `EtatVivant` doit renvoyer un `EtatMort` et inversement. Pour éviter de créer un objet à chaque itération, ces deux états peuvent être des objets uniques et partagés (un seul `EtatVivant` et un seul `EtatMort` pour toute la grille).
7. **Robustesse** : `LecteurFichier` doit gérer le fichier absent, les dimensions incohérentes et les valeurs autres que 0 ou 1.
