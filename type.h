#include <vector>

#ifndef TYPE_H
#define TYPE_H

#endif // TYPE_H

#pragma once

typedef std::vector <char> ligne; // un type représentant une ligne de la grille
typedef std::vector <ligne> matrice2D; // un type représentant la grille
struct position {
    unsigned abscisse;
    unsigned ordonnee;
}; // un type représentant une coordonnée dans la grille