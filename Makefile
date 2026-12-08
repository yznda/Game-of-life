# Makefile du jeu de la vie
#
#   make            compile le programme principal (./main)
#   make test       compile et lance les tests unitaires (sans SFML)
#   make clean      supprime les exécutables
#
# Compilateur : clang++ comme dans l'exemple SFML fourni.
#   Autre compilateur :         make CXX=g++
#   SFML installé ailleurs :    make SFML_DIR=/opt/homebrew/opt/sfml@2

CXX      = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude

# Chemin optionnel vers une installation de SFML 2 (en-têtes + bibliothèques)
SFML_DIR ?=
ifneq ($(SFML_DIR),)
  CXXFLAGS += -I$(SFML_DIR)/include
  LDFLAGS  += -L$(SFML_DIR)/lib -Wl,-rpath,$(SFML_DIR)/lib
endif

# Seuls les modules utilisés sont liés (pas d'audio ni de réseau).
# Les bibliothèques sont placées APRÈS les sources : certains éditeurs de
# liens (Linux) ignorent sinon les symboles SFML.
LIBS_SFML = -lsfml-graphics -lsfml-window -lsfml-system

# Le cœur (domain + io) est partagé entre le programme et les tests.
SRC_COEUR = $(wildcard src/domain/*.cpp) $(wildcard src/io/*.cpp)
SRC_APP   = $(SRC_COEUR) $(wildcard src/console/*.cpp) $(wildcard src/gui/*.cpp) $(wildcard src/app/*.cpp) src/main.cpp
SRC_TESTS = $(SRC_COEUR) $(wildcard tests/*.cpp)
HEADERS   = $(shell find include tests -name '*.hpp')

all: main

main: $(SRC_APP) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC_APP) -o $@ $(LDFLAGS) $(LIBS_SFML)

# Les tests ne lient PAS SFML : preuve du découplage métier / graphique.
tests_unitaires: $(SRC_TESTS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -Itests $(SRC_TESTS) -o $@

test: tests_unitaires
	./tests_unitaires

clean:
	rm -f main tests_unitaires

.PHONY: all test clean
