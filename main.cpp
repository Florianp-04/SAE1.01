#include <iostream>
#include <cctype>


// Fichiers segmentés
#include <constantes.h>
#include <labyrinthe.h>
#include <affichage.h>
#include <jeu.h>

using namespace std;



ushort ppal () {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;
    unsigned lSize;
    unsigned cSize;
    ushort nbCoup;
    char move;

    cout << "Nombre du ligne : ";
    cin >> lSize;
    cout << "Nombre de colonne : ";
    cin >> cSize;

    initMat (matriceJeu, lSize, cSize, joueur, drapeau);
    clearScreen();
    afficheMatrice2D(matriceJeu);

    while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
        bougeJeton(matriceJeu, move, joueur, nbCoup);
    }

    return nbCoup;
}

int main () {
    ppal();
    return 0;
}