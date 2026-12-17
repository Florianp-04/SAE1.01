#include <string>
#include <vector>
#include "type.h"

#ifndef MODEJEU_H
#define MODEJEU_H

unsigned short foncNbCoup (std::vector<unsigned short> tabNbCoup);
unsigned short modeAlea();
unsigned short modeChoixNiveau();
unsigned short modeCamp();
unsigned short modeFichierCharge (const std::string nomFichier, std::vector<unsigned short> & nbCoup);
unsigned short mode2Joueurs (const std::string nomFichier);

#endif // MODEJEU_H
