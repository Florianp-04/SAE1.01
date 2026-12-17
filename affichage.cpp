#include <iostream>
#include <constantes.h>
#include <affichage.h>
#include "jeu.h"

void clearScreen () {
    std::cout << "\033[H\033[2J";
}

void couleur (const unsigned & coul) {
    std::cout << "\033[" << coul <<"m";
}


void afficheMatrice2D (const matrice2D & mat) {
    for (size_t i {0} ; i <= mat[0].size() *2 ; i++) {
        std::cout << '-';
    }
    std::cout << std::endl;
    for (size_t y {0} ; y < mat.size() ; y++) {
        for (size_t x {0} ; x < mat[0].size() ; x++) {
            if (mat[y][x] == kSymboleJoueur1) {
                std::cout << '|';
                couleur(kRouge);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kSymboleArrivee) {
                std::cout << '|';
                couleur(kBleu);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kMur) {
                std::cout << '|';
                couleur(kMagenta);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kGarde) {
                std::cout << '|';
                couleur(kJaune);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x]== kCeinture){
                int couleurTmp;
                std::cout << '|';
                randint(0, 6, couleurTmp);
                couleur(kCouleur[couleurTmp]);
                std::cout << mat[y][x];
                couleur(kReset);
            }else {
                std::cout << '|' << mat[y][x];
            }
        }
        std::cout << '|' << std::endl;
    }
    for (size_t i {0} ; i <= mat[0].size()*2 ; i++) {
        std::cout << '-';
    }
    std::cout << std::endl;

}
