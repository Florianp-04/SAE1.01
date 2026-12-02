#include <type.h>
#include <constantes.h>

#ifndef JEU_H
#define JEU_H

#endif // JEU_H

char getch();
void bougeJeton (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup);
void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau);

