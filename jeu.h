#include <vector>
#include "type.h"
#include "constantes.h"

#ifndef JEU_H
#define JEU_H

#endif // JEU_H

char getch();
void randint(const int & min, const int & max, int & res);
void bougeJeton (matrice2D & mat, char deplacement, position & pos, std::vector <position> & posPortailDep, std::vector <position> & posPortailArr, unsigned short & nbCoup, int & niveau);
void bougeJeton2Joueurs (matrice2D & mat, char deplacement, position & posP1, position & posP2, unsigned short & nbCoup);
void deplacementMob (matrice2D & mat,std::vector <position> & posGardes, std::vector<int> & direction);
void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau);


