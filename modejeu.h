#include <string>
#include <vector>
#include "type.h"

#ifndef MODEJEU_H
#define MODEJEU_H

unsigned short modeAlea();
unsigned short modeCamp();
unsigned short modeFichierCharge (const std::string nomFichier);
unsigned short chargementFichierCamp (const std::string nomFichier,
                                     std::vector <position> & portailDep,
                                     std::vector <position> & portailArr,
                                     position & cle,
                                     std::vector <position> & garde,
                                     position & ceinture);
unsigned short mode2Joueurs (const std::string nomFichier);

#endif // MODEJEU_H
#include <string>
#include <type.h>

#ifndef MODEJEU_H
#define MODEJEU_H

unsigned short modeAlea();
unsigned short modeCamp();
unsigned short modeFichierCharge (const std::string nomFichier);
unsigned short chargementFichierCamp (const std::string nomFichier,
                                     position & portailDep,
                                     position & portailArr,
                                     position & cle,
                                     position & garde,
                                     position & ceinture);
unsigned short mode2Joueurs (const std::string nomFichier);

#endif // MODEJEU_H
