#include <iostream>
#include <constantes.h>
#include <affichage.h>
#include <fstream>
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
                //couleur(kMagenta);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kPortail) {
                std::cout << '|';
                couleur(kCyan);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kGarde) {
                std::cout << '|';
                couleur(kJaune);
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

void afficheMatrice2DJour (const matrice2D & mat) {
    position posJoueur;
    position posJoueurDeb;
    position posJoueurFin;


    for (size_t y {0} ; y < mat.size() ; y++) {
        for (size_t x {0} ; x < mat[0].size() ; x++) {
            if (mat[y][x] == kSymboleJoueur1) {
                posJoueur.ordonnee = y;
                posJoueur.abscisse = x;
            }
        }
    }
    if (posJoueur.abscisse < 5)
        posJoueurDeb.abscisse = 0;
    else
        posJoueurDeb.abscisse = posJoueur.abscisse - 5;
    if (posJoueur.abscisse > mat[0].size()-5)
        posJoueurFin.abscisse = mat[0].size()-1;
    else
        posJoueurFin.abscisse = posJoueur.abscisse + 5;

    if (posJoueur.ordonnee < 5)
        posJoueurDeb.ordonnee = 0;
    else
        posJoueurDeb.ordonnee = posJoueur.ordonnee - 5;
    if (posJoueur.ordonnee > mat.size()-6)
        posJoueurFin.ordonnee = mat.size()-1;
    else
        posJoueurFin.ordonnee = posJoueur.ordonnee + 5;

    clearScreen();
    for (size_t e {0} ; e < posJoueurDeb.ordonnee ; e++) {
        std::cout << kVide << std::endl;
    }
    for (size_t y {posJoueurDeb.ordonnee} ; y < posJoueurFin.ordonnee+1 ; y++) {
        for (size_t e {0} ; e < posJoueurDeb.abscisse ; e++) {
            std::cout << kVide;
        }

        for (size_t x {posJoueurDeb.abscisse} ; x < posJoueurFin.abscisse+1 ; x++) {

            if (mat[y][x] == kSymboleJoueur1) {
                couleur(kRouge);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kSymboleArrivee) {
                couleur(kBleu);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kMur) {
                couleur(kReset);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kGarde) {
                couleur(kJaune);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x]== kCeinture){
                int couleurTmp;
                randint(0, 6, couleurTmp);
                couleur(kCouleur[couleurTmp]);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kPortail) {
                couleur(kCyan);
                std::cout << mat[y][x];
                couleur(kReset);
            }else {
                std::cout << mat[y][x];
            }
        }
        std::cout << std::endl;
    }
    for (size_t e {posJoueurFin.ordonnee} ; e < mat.size() ; e++) {
        std::cout << std::endl;
    }

}

void afficheMatrice2DNuit (const matrice2D & mat) {
    position posJoueur;
    position posJoueurDeb;
    position posJoueurFin;


    for (size_t y {0} ; y < mat.size() ; y++) {
        for (size_t x {0} ; x < mat[0].size() ; x++) {
            if (mat[y][x] == kSymboleJoueur1) {
                posJoueur.ordonnee = y;
                posJoueur.abscisse = x;
            }
        }
    }
    if (posJoueur.abscisse < 3)
        posJoueurDeb.abscisse = 0;
    else
        posJoueurDeb.abscisse = posJoueur.abscisse - 3;
    if (posJoueur.abscisse > mat[0].size()-3)
        posJoueurFin.abscisse = mat[0].size()-1;
    else
        posJoueurFin.abscisse = posJoueur.abscisse + 3;

    if (posJoueur.ordonnee < 3)
        posJoueurDeb.ordonnee = 0;
    else
        posJoueurDeb.ordonnee = posJoueur.ordonnee - 3;
    if (posJoueur.ordonnee > mat.size()-4)
        posJoueurFin.ordonnee = mat.size()-1;
    else
        posJoueurFin.ordonnee = posJoueur.ordonnee + 3;

    clearScreen();
    for (size_t e {0} ; e < posJoueurDeb.ordonnee ; e++) {
        std::cout << kVide << std::endl;
    }
    for (size_t y {posJoueurDeb.ordonnee} ; y < posJoueurFin.ordonnee+1 ; y++) {
        for (size_t e {0} ; e < posJoueurDeb.abscisse ; e++) {
            std::cout << kVide;
        }

        for (size_t x {posJoueurDeb.abscisse} ; x < posJoueurFin.abscisse+1 ; x++) {

            if (mat[y][x] == kSymboleJoueur1) {
                couleur(kRouge);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kSymboleArrivee) {
                couleur(kBleu);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kMur) {
                couleur(kMagenta);
                couleur(kMagenta);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kGarde) {
                couleur(kJaune);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x]== kCeinture){
                int couleurTmp;
                randint(0, 6, couleurTmp);
                couleur(kCouleur[couleurTmp]);
                std::cout << mat[y][x];
                couleur(kReset);
            }else if (mat[y][x] == kPortail) {
                couleur(kCyan);
                std::cout << mat[y][x];
                couleur(kReset);
            }else {
                std::cout << mat[y][x];
            }
        }
        std::cout << std::endl;
    }
    for (size_t e {posJoueurFin.ordonnee} ; e < mat.size() ; e++) {
        std::cout << std::endl;
    }

}

bool tableauDesScores() {
    std::ifstream ifs;
    std::string ligne;
    std::vector <std::string> clef;
    std::vector <int> val;
    ifs.open("../../save/scores.yaml");
    if (!ifs.is_open()) {
        return false;
    }
    while (true) {
        getline(ifs, ligne);
        if (ifs.eof()) break;
        if (ligne != ""){
            clef.push_back(ligne.substr(0, ligne.find(':')));
            val.push_back(std::stoi(ligne.substr(ligne.find(':')+1)));
        }
    }
    for (int i = 0; i < val.size() - 1; ++i) {
        int Min = i;

        for (int j = i + 1; j < val.size(); ++j) {
            if (val[j] < val[Min]) {
                Min = j;
            }
        }
        if (Min != i) {
            int echange;
            std::string echan;
            echange = val[i];
            val[i] = val[Min];
            val[Min] = echange;

            echan = clef[i];
            clef[i] = clef[Min];
            clef[Min] = echan;
        }
    }
    std::string Maj;
    int i = 0;
    while (i<clef.size() && i < 10) {
        for (int j =0; j<clef[i].size(); ++j) {
            Maj += toupper(clef[i][j]);
        }
        std::cout << i+1 << " : " << val[i] << " coups" << "\t-----> " << Maj <<  std::endl << std::endl;
        ++i;
        Maj = "";
    }
    return true;
}
