//#include <iostream>
#include "menu.h"
#include <cctype>

// Fichiers segmentés
/*#include <constantes.h>
#include <labyrinthe.h>
#include <affichage.h>
#include <jeu.h>*/
#include <menu.h>
#include <cstdlib>
#include <ctime>

using namespace std;

int main () {
    //ppal();
    srand(time(NULL)); // Initialisation du random
    menu();
    return 0;
}
