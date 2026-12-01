#include <type.h>

#ifndef LABYRINTHE_H
#define LABYRINTHE_H


void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes);
bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);


#endif // LABYRINTHE_H

