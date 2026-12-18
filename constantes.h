#include <vector>
#include <fstream>
#include <map>
#include "parametre.h"

#ifndef CONSTANTES_H
#define CONSTANTES_H

#endif // CONSTANTES_H

#pragma once

// Couleur
const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);
const std::vector<unsigned> kCouleur {kNoir,kRouge,kVert,kJaune,kBleu,kMagenta,kCyan};

// Mouvement
const char kHaut ('z');
const char kBas ('s');
const char kGauche ('q');
const char kDroite ('d');
const char kHautP2 ('i');
const char kBasP2 ('k');
const char kGaucheP2 ('j');
const char kDroiteP2 ('l');

const char kSymboleJoueur1 = 'X';
const char kSymboleJoueur2 = 'G';
const char kSymboleArrivee = 'O';
const char kVide           = ' ';
const char kMur            = '#';

// Objets
const char kPortail = 'P';
const char kCle = 'C';
const char kGarde = 'G';
const char kCeinture = 'F';

const std::map<std::string, char> parametre = fonctionParametre();
