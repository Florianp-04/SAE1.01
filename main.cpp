#include <iostream>
#include <cctype>
#include <vector>
#include <termios.h>
#include <unistd.h>

// Fichiers segmentés
#include <constantes.h>
#include <labyrinthe.h>
#include <affichage.h>

using namespace std;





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

void bougeJeton (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup) {
    deplacement = getch();
    if (deplacement == kHaut && pos.ordonnee > 0 && mat[pos.ordonnee-1][pos.abscisse] != kMur) {
        pos.ordonnee--;
        mat[pos.ordonnee+1][pos.abscisse] = kVide;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        nbCoup++;

    }else if (deplacement == kBas && pos.ordonnee < mat.size()-1 && mat[pos.ordonnee+1][pos.abscisse] != kMur) {
        pos.ordonnee++;
        mat[pos.ordonnee-1][pos.abscisse] = kVide;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        nbCoup++;

    }else if (deplacement == kGauche && pos.abscisse > 0 && mat[pos.ordonnee][pos.abscisse-1] != kMur) {
        pos.abscisse--;
        mat[pos.ordonnee][pos.abscisse+1] = kVide;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        nbCoup++;

    }else if (deplacement == kDroite && pos.abscisse < mat[0].size()-1 && mat[pos.ordonnee][pos.abscisse+1] != kMur) {
        pos.abscisse++;
        mat[pos.ordonnee][pos.abscisse-1] = kVide;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        nbCoup++;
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
    /*positionJoueur.abscisse = nbColumn - 1;
                positionJoueur.ordonnee = 0;
                mat [positionJoueur.ordonnee][positionJoueur.abscisse] = kSymboleJoueur1;

                posDrapeau.abscisse = 0;
                posDrapeau.ordonnee = nbligne - 1;
                mat [posDrapeau.ordonnee][posDrapeau.abscisse] = kSymboleArrivee;*/
}

ushort ppal () {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;
    unsigned lSize;
    unsigned cSize;
    ushort nbCoup;
    char move;

    cout << "prédéfinie - 1" << endl << "aléatoire - 2" << endl;
    cin >> choix;
    if (choix == 1) {
        clearScreen();
        possible = initJeuFichier ("niveau1.yaml", matriceJeu, joueur, drapeau);
        if (possible) afficheMatrice2D(matriceJeu);
        else return 0;
    }

    else {
        cout << "Nombre du ligne : ";
        cin >> lSize;
        cout << "Nombre de colonne : ";
        cin >> cSize;
        initMat (matriceJeu, lSize, cSize, joueur, drapeau);
        clearScreen();
        afficheMatrice2D(matriceJeu);
    }

    while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
        bougeJeton(matriceJeu, move, joueur, nbCoup);
    }

    return nbCoup;
}

int main () {
    ppal();
    return 0;
}
