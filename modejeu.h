#include <string>
#include <vector>

#ifndef MODEJEU_H
#define MODEJEU_H

unsigned short foncNbCoup (std::vector<unsigned short> tabNbCoup);
unsigned short modeAlea();
unsigned short modeChoixNiveau();
unsigned short modeCamp();
bool modeFichierCharge (const std::string nomFichier, std::vector <unsigned short> & tabNbCoup, unsigned & niveau);
    unsigned short mode2Joueurs (const std::string nomFichier);

#endif // MODEJEU_H
