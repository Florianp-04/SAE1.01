#include "jeu.h"
#include "affichage.h"
#include "termios.h"
#include "unistd.h"
#include "labyrinthe.h"
#include <cstdlib>
#include <ctime>
#include "constantes.h"

void randint(const int & min, const int & max, int & res)
{
    res = min + rand() % (max - min + 1);
}


char getch() {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
}

void bougeJeton (matrice2D & mat, char deplacement, position & pos, std::vector <position> & posPortailDep, std::vector <position> & posPortailArr, unsigned short & nbCoup, unsigned & niveau) {
    //deplacement = getch();
    if (deplacement == parametre.at("kHaut") && pos.ordonnee > 0 && mat[pos.ordonnee-1][pos.abscisse] != kMur) {
        if (mat[pos.ordonnee-1][pos.abscisse] == kVide || mat[pos.ordonnee-1][pos.abscisse] == kSymboleArrivee) {
            pos.ordonnee--;
            mat[pos.ordonnee+1][pos.abscisse] = kVide;
            mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
            nbCoup++;
        }
        else {
            for (size_t i=0; i<posPortailDep.size(); ++i){
                if (pos.ordonnee-1 == posPortailDep[i].ordonnee && pos.abscisse == posPortailDep[i].abscisse) {
                    mat[pos.ordonnee][pos.abscisse] = kVide;
                    mat[posPortailArr[i].ordonnee-1][posPortailArr[i].abscisse] = kSymboleJoueur1;
                    pos.ordonnee = posPortailArr[i].ordonnee-1;
                    pos.abscisse = posPortailArr[i].abscisse;
                    nbCoup++;
                }
                else if (pos.ordonnee-1 == posPortailArr[i].ordonnee && pos.abscisse == posPortailArr[i].abscisse) {
                    mat[pos.ordonnee][pos.abscisse] = kVide;
                    mat[posPortailDep[i].ordonnee-1][posPortailDep[i].abscisse] = kSymboleJoueur1;
                    pos.ordonnee = posPortailDep[i].ordonnee-1;
                    pos.abscisse = posPortailDep[i].abscisse;
                    nbCoup++;
                }
            }
        }

    }

    else if (deplacement == parametre.at("kBas") && pos.ordonnee < mat.size()-1 && mat[pos.ordonnee+1][pos.abscisse] != kMur) {
        if (mat[pos.ordonnee+1][pos.abscisse] == kVide || mat[pos.ordonnee+1][pos.abscisse] == kSymboleArrivee){
            pos.ordonnee++;
            mat[pos.ordonnee-1][pos.abscisse] = kVide;
            mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
            nbCoup++;
        }
        else {
            for (size_t i=0; i<posPortailDep.size(); ++i){
                if (pos.ordonnee+1 == posPortailDep[i].ordonnee && pos.abscisse == posPortailDep[i].abscisse) {
                    mat[pos.ordonnee][pos.abscisse] = kVide;
                    mat[posPortailArr[i].ordonnee+1][posPortailArr[i].abscisse] = kSymboleJoueur1;
                    pos.ordonnee = posPortailArr[i].ordonnee+1;
                    pos.abscisse = posPortailArr[i].abscisse;
                    nbCoup++;
                }
                else if (pos.ordonnee+1 == posPortailArr[i].ordonnee && pos.abscisse == posPortailArr[i].abscisse) {
                    mat[pos.ordonnee][pos.abscisse] = kVide;
                    mat[posPortailDep[i].ordonnee+1][posPortailDep[i].abscisse] = kSymboleJoueur1;
                    pos.ordonnee = posPortailDep[i].ordonnee+1;
                    pos.abscisse = posPortailDep[i].abscisse;
                    nbCoup++;
                }
            }
        }
    }

    else if (deplacement == parametre.at("kGauche") && pos.abscisse > 0 && mat[pos.ordonnee][pos.abscisse-1] != kMur) {
        if (mat[pos.ordonnee][pos.abscisse-1] == kVide || mat[pos.ordonnee][pos.abscisse-1] == kSymboleArrivee) {
            pos.abscisse--;
            mat[pos.ordonnee][pos.abscisse+1] = kVide;
            mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
            nbCoup++;
        }
        else {
            for (size_t i=0; i<posPortailDep.size(); ++i){
                if (pos.ordonnee == posPortailDep[i].ordonnee && pos.abscisse-1 == posPortailDep[i].abscisse) {
                    mat[pos.ordonnee][pos.abscisse] = kVide;
                    mat[posPortailArr[i].ordonnee][posPortailArr[i].abscisse-1] = kSymboleJoueur1;
                    pos.ordonnee = posPortailArr[i].ordonnee;
                    pos.abscisse = posPortailArr[i].abscisse-1;
                    nbCoup++;
                }
                else if (pos.ordonnee == posPortailArr[i].ordonnee && pos.abscisse-1 == posPortailArr[i].abscisse) {
                    mat[pos.ordonnee][pos.abscisse] = kVide;
                    mat[posPortailDep[i].ordonnee][posPortailDep[i].abscisse-1] = kSymboleJoueur1;
                    pos.ordonnee = posPortailDep[i].ordonnee;
                    pos.abscisse = posPortailDep[i].abscisse-1;
                    nbCoup++;
                }
            }
        }
    }

    else if (deplacement == parametre.at("kDroite") && pos.abscisse < mat[0].size()-1 && mat[pos.ordonnee][pos.abscisse+1] != kMur) {
        if (mat[pos.ordonnee][pos.abscisse+1] == kVide || mat[pos.ordonnee][pos.abscisse+1] == kSymboleArrivee) {
            pos.abscisse++;
            mat[pos.ordonnee][pos.abscisse-1] = kVide;
            mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
            nbCoup++;
        }
        else {
            for (size_t i=0; i<posPortailDep.size(); ++i){
                if (pos.ordonnee == posPortailDep[i].ordonnee && pos.abscisse+1 == posPortailDep[i].abscisse) {
                    mat[pos.ordonnee][pos.abscisse] = kVide;
                    mat[posPortailArr[i].ordonnee][posPortailArr[i].abscisse+1] = kSymboleJoueur1;
                    pos.ordonnee = posPortailArr[i].ordonnee;
                    pos.abscisse = posPortailArr[i].abscisse+1;
                    nbCoup++;
                }
                else if (pos.ordonnee == posPortailArr[i].ordonnee && pos.abscisse+1 == posPortailArr[i].abscisse) {
                    mat[pos.ordonnee][pos.abscisse] = kVide;
                    mat[posPortailDep[i].ordonnee][posPortailDep[i].abscisse+1] = kSymboleJoueur1;
                    pos.ordonnee = posPortailDep[i].ordonnee;
                    pos.abscisse = posPortailDep[i].abscisse+1;
                    nbCoup++;
                }
            }
        }
    }
    clearScreen();
    unsigned vue;
    if (niveau == 1 || niveau == 2) {
        afficheMatrice2D(mat);
    }
    else if (niveau == 3 || niveau == 4 || niveau == 5) {
        vue = 5;
        afficheMatrice2DJour(mat, vue);
    }
    else if (niveau == 6 || niveau == 7 || niveau == 8) {
        vue = 3;
        afficheMatrice2DJour(mat, vue);
    }
    else if (9) {
        vue = 1;
        afficheMatrice2DJour(mat, vue);
    }


}

void bougeJeton2Joueurs (matrice2D & mat, char deplacement, position & posP1, position & posP2, unsigned short & nbCoup) {
    //deplacement = getch();
    if (deplacement == kHaut && posP1.ordonnee > 0 && mat[posP1.ordonnee-1][posP1.abscisse] != kMur) {
        posP1.ordonnee--;
        mat[posP1.ordonnee+1][posP1.abscisse] = kVide;
        mat[posP1.ordonnee][posP1.abscisse] = kSymboleJoueur1;
        nbCoup++;

    }else if (deplacement == kBas && posP1.ordonnee < mat.size()-1 && mat[posP1.ordonnee+1][posP1.abscisse] != kMur) {
        posP1.ordonnee++;
        mat[posP1.ordonnee-1][posP1.abscisse] = kVide;
        mat[posP1.ordonnee][posP1.abscisse] = kSymboleJoueur1;
        nbCoup++;

    }else if (deplacement == kGauche && posP1.abscisse > 0 && mat[posP1.ordonnee][posP1.abscisse-1] != kMur) {
        posP1.abscisse--;
        mat[posP1.ordonnee][posP1.abscisse+1] = kVide;
        mat[posP1.ordonnee][posP1.abscisse] = kSymboleJoueur1;
        nbCoup++;

    }else if (deplacement == kDroite && posP1.abscisse < mat[0].size()-1 && mat[posP1.ordonnee][posP1.abscisse+1] != kMur) {
        posP1.abscisse++;
        mat[posP1.ordonnee][posP1.abscisse-1] = kVide;
        mat[posP1.ordonnee][posP1.abscisse] = kSymboleJoueur1;
        nbCoup++;
    }else if (deplacement == kHautP2
               && posP2.ordonnee > 0
               && mat[posP2.ordonnee-1][posP2.abscisse] != kMur
               && mat[posP2.ordonnee-1][posP2.abscisse] != kSymboleArrivee) {
        posP2.ordonnee--;
        mat[posP2.ordonnee+1][posP2.abscisse] = kVide;
        mat[posP2.ordonnee][posP2.abscisse] = kSymboleJoueur2;

    }else if (deplacement == kBasP2
               && posP2.ordonnee < mat.size()-1
               && mat[posP2.ordonnee+1][posP2.abscisse] != kMur
               && mat[posP2.ordonnee+1][posP2.abscisse] != kSymboleArrivee) {
        posP2.ordonnee++;
        mat[posP2.ordonnee-1][posP2.abscisse] = kVide;
        mat[posP2.ordonnee][posP2.abscisse] = kSymboleJoueur2;

    }else if (deplacement == kGaucheP2
               && posP2.abscisse > 0
               && mat[posP2.ordonnee][posP2.abscisse-1] != kMur
               && mat[posP2.ordonnee][posP2.abscisse-1] != kSymboleArrivee) {
        posP2.abscisse--;
        mat[posP2.ordonnee][posP2.abscisse+1] = kVide;
        mat[posP2.ordonnee][posP2.abscisse] = kSymboleJoueur2;

    }else if (deplacement == kDroiteP2
               && posP2.abscisse < mat[0].size()-1
               && mat[posP2.ordonnee][posP2.abscisse+1] != kMur
               && mat[posP2.ordonnee][posP2.abscisse+1] != kSymboleArrivee) {
        posP2.abscisse++;
        mat[posP2.ordonnee][posP2.abscisse-1] = kVide;
        mat[posP2.ordonnee][posP2.abscisse] = kSymboleJoueur2;
    }
    clearScreen();
    afficheMatrice2D(mat);
}

void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau) {
    if (nbligne < 5) nbligne = 5;
    if (nbColumn < 5) nbColumn = 5;
    if (nbligne % 2 == 0) nbligne++;
    if (nbColumn % 2 == 0) nbColumn++;

    genererLabyrinthe(mat, nbligne, nbColumn);

    for (size_t y {0} ; y < mat.size() ; y++) {
        for (size_t x {0} ; x < mat[0].size() ; x++) {
            if (mat[y][x] == kSymboleJoueur1) {
                positionJoueur.abscisse = x;
                positionJoueur.ordonnee = y;
            }else if (mat[y][x] == kSymboleArrivee) {
                posDrapeau.abscisse = x;
                posDrapeau.ordonnee = y;
            }
        }
    }
}

void deplacementMob (matrice2D & mat,std::vector <position> & posGardes, std::vector<int> & direction) {
    unsigned deplacementMob = 0;
    int aleatoire = 0 ;
    for (size_t i = 0 ; i < posGardes.size() ; ++i){
        while (deplacementMob<1) {
            if (direction[i] == 0) {
                if ((mat[posGardes[i].ordonnee - 1][posGardes[i].abscisse] == kVide || mat[posGardes[i].ordonnee - 1][posGardes[i].abscisse] == kSymboleJoueur1) && posGardes[i].ordonnee-1 > 0) {
                    deplacementMob+=1;
                    mat[posGardes[i].ordonnee][posGardes[i].abscisse] = kVide;
                    posGardes[i].ordonnee -= 1;
                    mat[posGardes[i].ordonnee][posGardes[i].abscisse] = kGarde;
                }
                else {
                    while (direction[i] == 0) {
                        randint(0, 3, direction[i]);
                    }
                }
            }

            else if (direction[i] == 1){
                if ((mat[posGardes[i].ordonnee + 1][posGardes[i].abscisse] == kVide || mat[posGardes[i].ordonnee + 1][posGardes[i].abscisse] == kSymboleJoueur1)  && posGardes[i].ordonnee+1< mat.size()){
                    deplacementMob+=1;
                    mat[posGardes[i].ordonnee][posGardes[i].abscisse] = kVide;
                    posGardes[i].ordonnee += 1;
                    mat[posGardes[i].ordonnee][posGardes[i].abscisse] = kGarde;
                }
                else {
                    while (direction[i] == 1) {
                        randint(0, 3, direction[i]);
                    }
                }
            }

            else if (direction[i] == 2){
                if ((mat[posGardes[i].ordonnee][posGardes[i].abscisse-1] == kVide || mat[posGardes[i].ordonnee][posGardes[i].abscisse-1] == kSymboleJoueur1) && posGardes[i].abscisse-1 > 0){
                    deplacementMob+=1;
                    mat[posGardes[i].ordonnee][posGardes[i].abscisse] = kVide;
                    posGardes[i].abscisse -= 1;
                    mat[posGardes[i].ordonnee][posGardes[i].abscisse] = kGarde;
                }
                else {
                    while (direction[i] == 2) {
                        randint(0, 3, direction[i]);
                    }
                }
            }

            else if (direction[i] == 3){
                if ((mat[posGardes[i].ordonnee][posGardes[i].abscisse+1] == kVide || mat[posGardes[i].ordonnee][posGardes[i].abscisse+1] == kSymboleJoueur1) && posGardes[i].abscisse+1< mat[0].size()) {
                    deplacementMob+=1;
                    mat[posGardes[i].ordonnee][posGardes[i].abscisse] = kVide;
                    posGardes[i].abscisse += 1;
                    mat[posGardes[i].ordonnee][posGardes[i].abscisse] = kGarde;
                }
                else {
                    while (direction[i] == 3) {
                        randint(0, 3, direction[i]);
                    }
                }
            }

            randint(0, 1000, aleatoire);
            if (aleatoire%2==0) {
                int anciennedirection = direction[i];
                while(direction[i]==anciennedirection){
                    randint(0, 3, direction[i]);
                }

            }
        }
        deplacementMob = 0;
    }
}
