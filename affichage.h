#include "type.h"

#ifndef AFFICHAGE_H
#define AFFICHAGE_H

// Fonctions d'affichage
bool tableauDesScores();

// Affiche la matrice (la map)
void afficheMatrice2D (const matrice2D & mat);

// Affiche la matrice à un rayon max autour du joueur uniquement
void afficheMatrice2DJour (const matrice2D & mat);

void afficheMatrice2DNuit (const matrice2D & mat);

// Clear le terminal
void clearScreen ();

// Modifie la couleur actuelle
void couleur (const unsigned & coul);

#endif // AFFICHAGE_H

