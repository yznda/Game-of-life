<div align="center">

# Jeu de la vie — Conway

**Automate cellulaire de John Conway en C++ orienté objet, avec un mode console et une interface graphique SFML.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![SFML](https://img.shields.io/badge/SFML-2.6-8CC445?logo=sfml&logoColor=white)
![Tests](https://img.shields.io/badge/tests-20%2F20-success)
![Warnings](https://img.shields.io/badge/warnings-0-success)
![SOLID](https://img.shields.io/badge/architecture-SOLID-blueviolet)

<img src="docs/assets/jeu_de_la_vie.gif" alt="Animation du jeu de la vie : un canon de Gosper qui tire des planeurs" width="640">

<sub><i>Canon à planeurs de Gosper : une structure fixe qui « tire » un planeur toutes les 30 générations.</i></sub>

</div>

---

## Sommaire

1. [Présentation](#présentation)
2. [Règles du jeu](#règles-du-jeu)
3. [Démarrage rapide](#démarrage-rapide)
4. [Utilisation](#utilisation)
5. [Format des fichiers](#format-des-fichiers)
6. [Architecture](#architecture)
7. [Arborescence](#arborescence)
8. [Tests unitaires](#tests-unitaires)
9. [Robustesse et performances](#robustesse-et-performances)
10. [Avancement du projet](#avancement-du-projet)
11. [Organisation Git](#organisation-git)
12. [Équipe](#équipe)

---

## Présentation

Le jeu de la vie est un **automate cellulaire** : une grille de cellules, chacune **vivante** ou **morte**, qui évolue génération après génération selon des règles locales très simples. De ces règles naissent des comportements étonnamment riches : structures stables, oscillateurs, vaisseaux qui se déplacent, canons qui en fabriquent.

Ce projet en propose une implémentation **non procédurale**, pensée pour illustrer la programmation orientée objet et les principes **SOLID** :

- le jeu, la grille et les cellules sont des **classes** ;
- l'état d'une cellule est une **hiérarchie de classes** exploitant le polymorphisme d'héritage ;
- les règles de calcul forment une **hiérarchie indépendante**, redéfinissable ;
- l'interface graphique est **totalement découplée** de la logique métier (les tests compilent sans SFML).

## Règles du jeu

Chaque cellule a **8 voisines** (les cases adjacentes, sans déborder de la grille). Pour passer de la génération `t` à `t+1` :

| Cellule | Voisines vivantes | Génération suivante |
| :--- | :---: | :--- |
| Morte | exactement **3** | naît |
| Vivante | **2** ou **3** | survit |
| Vivante | autre nombre | meurt (isolement ou surpopulation) |

La simulation s'arrête quand **l'automate n'évolue plus**, ou après un **nombre d'itérations fixé**.

## Démarrage rapide

### Prérequis

| Outil | Version |
| :--- | :--- |
| Compilateur C++ | clang++ ou g++ compatible **C++17** |
| SFML | **2.5 ou 2.6** (l'API SFML 3 est différente) |
| make | toute version récente |

<details>
<summary><b>Installer SFML 2</b></summary>

```bash
# Ubuntu / Debian
sudo apt install libsfml-dev

# macOS (Homebrew) : SFML 2 est disponible sous le nom sfml@2
brew install sfml@2
make SFML_DIR=$(brew --prefix sfml@2)
```

</details>

### Compiler et lancer

```bash
git clone <url-du-depot> && cd Game-of-life
make                                   # compile ./main
make test                              # compile et lance les tests unitaires
./main examples/canon_gosper.txt       # demande le mode au lancement
```

> Autre compilateur : `make CXX=g++`.

## Utilisation

```text
./main <fichier> [--mode console|graphique] [--iterations N] [--torique]
```

| Option | Rôle | Défaut |
| :--- | :--- | :--- |
| `<fichier>` | Chemin du fichier d'état initial | obligatoire |
| `--mode console` | Écrit chaque itération dans `<nom_du_fichier>_out/` | demandé au lancement |
| `--mode graphique` | Affiche la simulation dans une fenêtre SFML | demandé au lancement |
| `--iterations N` | Nombre maximal d'itérations | 100 (console), illimité (graphique) |
| `--torique` | Grille torique : les bords opposés sont reliés *(bonus)* | désactivé |

### Mode console

```console
$ ./main examples/glider.txt --mode console --iterations 20
Grille chargee : 5 lignes x 10 colonnes
Mode console : 20 iterations maximum, sortie dans examples/glider_out
12 iteration(s) ecrite(s).
Arret : l'automate n'evolue plus (stable a l'iteration 12).
```

Le dossier `examples/glider_out/` contient alors `iteration_0001.txt`, `iteration_0002.txt`… au même format que le fichier d'entrée.

### Mode graphique

La simulation démarre dès l'ouverture de la fenêtre. L'itération courante, la vitesse et l'état (pause, stable, fin) s'affichent dans la barre de titre.

<div align="center">
<img src="docs/assets/capture_mode_graphique.png" alt="Capture du mode graphique : canon de Gosper" width="560">
</div>

| Touche | Action |
| :---: | :--- |
| <kbd>↑</kbd> ou <kbd>+</kbd> | Accélérer (durée entre deux itérations ÷ 2, minimum 10 ms) |
| <kbd>↓</kbd> ou <kbd>−</kbd> | Ralentir (durée × 2, maximum 2 s) |
| <kbd>Espace</kbd> | Pause / reprise |
| <kbd>N</kbd> | Avancer d'une seule itération |
| <kbd>Échap</kbd> | Quitter |

### Exemples fournis

| Fichier | Motif | Comportement |
| :--- | :--- | :--- |
| `glider.txt` | Planeur (exemple de l'énoncé) | Se déplace, se bloque contre le bord, devient stable |
| `planeur_grand.txt` | Planeur sur 30 × 30 | Traverse la grille (essayez `--torique`) |
| `clignotant.txt` | Clignotant | Oscillateur de période 2 |
| `bloc.txt` | Bloc | Stable dès la première itération |
| `pulsar.txt` | Pulsar | Oscillateur de période 3 |
| `canon_gosper.txt` | Canon de Gosper | Produit un planeur toutes les 30 générations |
| `aleatoire_80x80.txt` | Grille aléatoire | Équivalent de l'exemple SFML fourni |
| `erreurs/*.txt` | Fichiers invalides | Démonstration de la gestion d'erreurs |

## Format des fichiers

- **Ligne 1** : dimensions de la grille, `lignes colonnes`.
- **Lignes suivantes** : une ligne de la grille par ligne de texte, `1` = vivante, `0` = morte, séparées par des espaces.

```text
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

Le même format est utilisé en **sortie** : un fichier produit par le mode console peut être relu par le programme.

## Architecture

Le code est organisé en **7 familles de classes**. Le cœur métier (familles 1 à 4) ne dépend d'aucune bibliothèque extérieure ; les autres couches l'utilisent, jamais l'inverse.

```mermaid
classDiagram
    direction TB

    class EtatCellule {
        <<abstract>>
        +estVivante() bool
        +etatSuivant(n, regle) EtatCellule&
    }
    class IRegle {
        <<interface>>
        +naitElle(n) bool
        +survitElle(n) bool
    }
    class IVoisinage {
        <<interface>>
        +voisines(x, y, largeur, hauteur)
    }
    class IEcrivain {
        <<interface>>
        +ecrire(grille, chemin)
    }
    class IApplication {
        <<interface>>
        +lancer()
    }

    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    IRegle <|.. RegleConway
    IVoisinage <|.. VoisinageBorne
    IVoisinage <|.. VoisinageTorique
    IEcrivain <|.. EcrivainFichier
    IApplication <|.. ModeConsole
    IApplication <|.. ModeGraphique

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
    LecteurFichier ..> Grille
    TesteurJeu ..> Jeu
```

| Famille | Classes | Responsabilité |
| :--- | :--- | :--- |
| 1. États | `EtatCellule`, `EtatVivant`, `EtatMort` | Ce qu'est une cellule et comment elle évolue (polymorphisme, objets uniques partagés) |
| 2. Règles | `IRegle`, `RegleConway` | La loi d'évolution, interchangeable (B3/S23) |
| 3. Voisinage | `IVoisinage`, `VoisinageBorne`, `VoisinageTorique` | Quelles cases sont voisines (borné ou torique) |
| 4. Cœur métier | `Cellule`, `Grille`, `Jeu` | Stockage, comptage des voisines, calcul des générations, détection de la stabilité |
| 5. Fichiers | `LecteurFichier`, `IEcrivain`, `EcrivainFichier` | Lecture validée du fichier d'entrée, écriture des résultats |
| 6. Modes | `IApplication`, `ModeConsole`, `ModeGraphique`, `AfficheurGrille` | Les deux façons d'utiliser le programme ; seule cette couche connaît SFML |
| 7. Tests | `TesteurJeu` | Vérifie l'état de la grille après *n* itérations |

### Principes SOLID appliqués

| Principe | Mise en œuvre |
| :--- | :--- |
| **S**ingle responsibility | `Grille` ne lit pas de fichier, `Jeu` n'écrit rien, `AfficheurGrille` ne contient aucune règle |
| **O**pen / closed | Le bonus torique a été ajouté par une nouvelle classe (`VoisinageTorique`) sans modifier `Grille` ni `Jeu` |
| **L**iskov substitution | Chaque classe fille respecte le contrat de sa mère ; les modes sont interchangeables pour `main()` |
| **I**nterface segregation | 5 interfaces de 1 ou 2 méthodes chacune |
| **D**ependency inversion | `Jeu`, `Grille` et `ModeConsole` reçoivent des abstractions par leur constructeur ; seuls `Assembleur` (appelé par `main`) et les tests créent des classes concrètes |

Les diagrammes de **classes**, d'**activité** et de **séquence** (PlantUML) sont dans [`docs/diagrammes/`](docs/diagrammes/).

## Arborescence

```text
Game-of-life/
├── Makefile
├── README.md
├── docs/
│   ├── assets/              # GIF et captures du README
│   └── diagrammes/          # classes, activité, séquence (PlantUML)
├── examples/                # fichiers d'entrée (+ erreurs/ : fichiers invalides)
├── include/                 # en-têtes (.hpp), mêmes sous-dossiers que src/
│   ├── IApplication.hpp
│   ├── app/                 # LigneDeCommande (options) et Assembleur (racine de composition)
│   ├── domain/              # cœur métier, sans SFML
│   ├── io/                  # lecture / écriture des fichiers
│   ├── console/             # mode console
│   └── gui/                 # mode graphique (SFML)
├── src/                     # sources (.cpp)
│   ├── main.cpp             # point d'entrée (20 lignes) : lit les options, assemble, lance
│   ├── app/  domain/  io/  console/  gui/
└── tests/                   # TesteurJeu + programme de tests
```

## Tests unitaires

```console
$ make test
[ OK ]    Regle de Conway (B3/S23)
[ OK ]    Polymorphisme des etats
[ OK ]    Motif stable : bloc
[ OK ]    Oscillateur : clignotant
[ OK ]    Vaisseau : planeur
...
[ OK ]    Erreur : formats invalides (13 cas)
[ OK ]    Ecriture puis relecture identique

20 / 20 tests reussis
```

La fonction centrale, demandée par l'énoncé, est paramétrée par la grille attendue et un nombre d'itérations :

```cpp
bool TesteurJeu::verifier(const Grille& grilleInitiale,
                          const Grille& grilleAttendue,
                          int nbIterations) const;
```

| Catégorie | Cas couverts |
| :--- | :--- |
| Motifs | bloc (stable), clignotant (oscillateur), planeur (vaisseau) |
| Cas limites | grille vide, cellule seule, bordures sans débordement |
| Extension torique | motif à cheval sur le bord, planeur qui fait le tour du tore |
| Conditions d'arrêt | arrêt sur stabilité, arrêt au nombre maximal |
| Fichiers | exemple de l'énoncé, fins de ligne Windows, aller-retour écriture / lecture |
| Erreurs | fichier absent et 13 formats invalides |

Les tests n'utilisent **aucune bibliothèque externe** et sont compilés **sans SFML**, ce qui prouve le découplage entre logique et affichage. Ils passent aussi sous AddressSanitizer et UndefinedBehaviorSanitizer.

## Robustesse et performances

**Robustesse** — chaque erreur produit un message précis et un code de retour non nul :

```console
$ ./main examples/erreurs/valeur_invalide.txt --mode console
Erreur : examples/erreurs/valeur_invalide.txt, ligne 3 : valeur « 2 » invalide (0 ou 1 attendu)
```

Sont détectés : fichier absent ou vide, en-tête invalide, dimensions nulles, négatives ou démesurées, valeurs autres que `0`/`1`, lignes trop courtes ou trop longues, lignes manquantes ou en trop, options inconnues. Les fins de ligne Windows (`\r\n`) sont acceptées.

**Performances** :

- grille stockée dans un seul `std::vector` contigu ;
- voisines de chaque case pré-calculées une seule fois ;
- deux objets d'état partagés par toutes les cellules (patron *Poids-mouche*) : aucune allocation par itération ;
- double tampon échangé par `std::swap` en temps constant ;
- stabilité détectée pendant le calcul, sans second parcours ;
- rendu SFML en un seul appel `draw()` grâce à un `sf::VertexArray`.

## Avancement du projet

### Étape 1 — Conception
- [x] Diagramme de classes
- [x] Diagramme d'activité
- [x] Diagramme de séquence

### Étape 2 — Mode console
- [x] Hiérarchie des états de cellule (polymorphisme)
- [x] Hiérarchie des règles, indépendante des états
- [x] Classes `Cellule`, `Grille`, `Jeu`
- [x] Lecture du fichier d'entrée avec gestion des erreurs
- [x] Calcul des itérations et détection de la stabilité
- [x] Écriture de chaque itération dans `<nom_du_fichier>_out`
- [x] Chemin du fichier passé en paramètre

### Étape 3 — Tests unitaires
- [x] Fonction de test paramétrée par la grille attendue et un nombre d'itérations
- [x] Motifs stables, oscillateurs, vaisseaux
- [x] Cas limites et cas d'erreur

### Étape 4 — Interface graphique
- [ ] Classe d'affichage sans logique métier
- [ ] Simulation lancée au démarrage
- [ ] Durée entre deux itérations contrôlable au clavier
- [ ] Même cœur métier que le mode console
- [ ] Choix du mode au lancement

### Extensions (bonus)
- [ ] Grille torique (`--torique`)
- [ ] Cellules obstacles
- [ ] Constructions pré-programmées au clavier
- [ ] Parallélisation du calcul

## Organisation Git

- Un dépôt commun, utilisé par les deux membres du binôme.
- Une branche par fonctionnalité (`feature/etats`, `feature/console`, `feature/gui`…), fusionnée dans `main` une fois validée et testée.
- Des commits **petits, fréquents et explicites**.
- Chaque membre est capable d'expliquer l'intégralité du code.

## Équipe

| Nom | Rôle |
| :--- | :--- |
| Barkache Amine | Developpeur |
| Tristan Sonn | Chef de projet |

<div align="center">
<sub>Projet de programmation orientée objet — CESI · C++17 · SFML</sub>
</div>
