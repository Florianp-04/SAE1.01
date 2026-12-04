#include <type.h>

#ifndef AFFICHAGE_H
#define AFFICHAGE_H

// Fonctions d'affichage

// Affiche la matrice (la map)
void afficheMatrice2D (const matrice2D & mat);

// Clear le terminal
void clearScreen ();

// Modifie la couleur actuelle
void couleur (const unsigned & coul);

#endif // AFFICHAGE_H

