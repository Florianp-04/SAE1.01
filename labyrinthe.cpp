#include "labyrinthe.h"
#include "constantes.h"
#include <vector>
#include <stack>
#include <random>
#include <algorithm>
#include <fstream>
#include <string>

using namespace std;

bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes) {
    return (ordonnee > 0 && ordonnee < static_cast<int>(nbLignes) - 1 &&
            abscisse > 0 && abscisse < static_cast<int>(nbColonnes) - 1);
}

bool initJeuFichier (const string & nomFichier,
                    matrice2D & mat,
                    position & posJoueur,
                    position & posDrapeau,
                    vector <position> & posPortailDep,
                    vector <position> & posPortailArr,
                    position & posCle,
                    vector <position> & posGarde,
                    position & posCeinture) {
    ifstream ifs;
    string ligne, clef;
    position pos;
    char nbligne, nbColumn;
    ifs.open(nomFichier);
    if (!ifs.is_open()) {
        return false;
    }

    while (true) {
        getline(ifs, ligne);
        clef = ligne.substr(0, ligne.find(':'));
        if (clef == "nbLignes") nbligne = stoi(ligne.substr(ligne.find(':')+1));
        else if (clef == "nbColonnes") nbColumn = stoi (ligne.substr(ligne.find(':')+1));
        if (clef == "joueur") {
            getline(ifs, ligne);
            posJoueur.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

            getline(ifs, ligne);
            posJoueur.abscisse = stoi(ligne.substr(ligne.find(':')+1));
        }

        else if (clef == "drapeau") {
            getline(ifs, ligne);
            posDrapeau.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

            getline(ifs, ligne);
            posDrapeau.abscisse = stoi(ligne.substr(ligne.find(':')+1));
        }

        else if (clef == "portailArr") {
            getline(ifs, ligne);
            pos.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

            getline(ifs, ligne);
            pos.abscisse = stoi(ligne.substr(ligne.find(':')+1));
            posPortailArr.push_back(pos);
        }

        else if (clef == "portailDep") {
            getline(ifs, ligne);
            pos.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

            getline(ifs, ligne);
            pos.abscisse = stoi(ligne.substr(ligne.find(':')+1));
            posPortailDep.push_back(pos);
        }

        else if (clef == "cle") {
            getline(ifs, ligne);
            posCle.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

            getline(ifs, ligne);
            posCle.abscisse = stoi(ligne.substr(ligne.find(':')+1));
        }

        else if (clef == "garde") {
            getline(ifs, ligne);
            pos.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

            getline(ifs, ligne);
            pos.abscisse = stoi(ligne.substr(ligne.find(':')+1));
            posGarde.push_back(pos);
        }

        else if (clef == "ceinture") {
            getline(ifs, ligne);
            posCeinture.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

            getline(ifs, ligne);
            posCeinture.abscisse = stoi(ligne.substr(ligne.find(':')+1));
        }

        else if (clef == "grille") break;
    }
    mat.resize(nbligne);
    for (char i=0; i < nbligne; ++i) {
        getline(ifs, ligne);
        ligne = ligne.substr(2);
        unsigned j = 0;
        while (j < ligne.size()){
            if (ligne[j]=='#') ligne[j] = kMur;
            if (ligne[j]==' ') ligne[j] = kVide;
            mat[i].push_back(ligne[j]);
            ++j;
        }
    }

    for (unsigned i=0; i<posPortailDep.size(); ++i) {
        if (posPortailDep[i].abscisse != 0 && posPortailDep[i].ordonnee != 0) mat[posPortailDep[i].ordonnee][posPortailDep[i].abscisse] = kPortail;

        if (posPortailArr[i].abscisse != 0 && posPortailArr[i].ordonnee != 0) mat[posPortailArr[i].ordonnee][posPortailArr[i].abscisse] = kPortail;
    }

    if (posCle.abscisse != 0 && posCle.ordonnee != 0) mat[posCle.ordonnee][posCle.abscisse] = kCle;

    for (unsigned i=0; i<posGarde.size(); ++i) {
        if (posGarde[i].abscisse != 0 && posGarde[i].ordonnee != 0) mat[posGarde[i].ordonnee][posGarde[i].abscisse] = kGarde;
    }

    if (posCeinture.abscisse != 0 && posCeinture.ordonnee != 0) mat[posCeinture.ordonnee][posCeinture.abscisse] = kCeinture;

    mat[posJoueur.ordonnee][posJoueur.abscisse] = kSymboleJoueur1;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = kSymboleArrivee;
    ifs.close();


    if (posJoueur.ordonnee < 0 || posJoueur.ordonnee > mat.size()-1 || posJoueur.abscisse < 0 || posJoueur.abscisse > mat[0].size()-1) return false;
    else if (mat[posJoueur.ordonnee][posJoueur.abscisse]==kMur) return false;
    else if (posDrapeau.ordonnee < 0 || posDrapeau.ordonnee > mat.size()-1 || posDrapeau.abscisse < 0 || posDrapeau.abscisse > mat[0].size()-1) return false;
    else if (nbligne < 5 || nbColumn < 5 || nbligne % 2 == 0 || nbColumn % 2 == 0) return false;
    else return true;
}



bool initJeuFichier2Joueurs (const string & nomFichier, matrice2D & mat, position & posJoueur1, position & posJoueur2, position & posDrapeau) {
    ifstream ifs;
    ifs.open(nomFichier);
    if (!ifs.is_open()) {
        return false;
    }

    string ligne, clef;
    char nbligne, nbColumn;

    getline(ifs, ligne);
    nbligne = stoi(ligne.substr(ligne.find(':')+1));

    getline(ifs, ligne);
    nbColumn = stoi (ligne.substr(ligne.find(':')+1));

    getline(ifs, ligne);
    clef = ligne.substr(0, ligne.find(':'));
    if (clef == "joueur1") {
        getline(ifs, ligne);
        posJoueur1.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

        getline(ifs, ligne);
        posJoueur1.abscisse = stoi(ligne.substr(ligne.find(':')+1));
    }

    getline(ifs, ligne);
    clef = ligne.substr(0, ligne.find(':'));
    if (clef == "joueur2") {
        getline(ifs, ligne);
        posJoueur2.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

        getline(ifs, ligne);
        posJoueur2.abscisse = stoi(ligne.substr(ligne.find(':')+1));
    }

    getline(ifs, ligne);
    clef = ligne.substr(0, ligne.find(':'));
    if (clef == "drapeau") {
        getline(ifs, ligne);
        posDrapeau.ordonnee = stoi(ligne.substr(ligne.find(':')+1));

        getline(ifs, ligne);
        posDrapeau.abscisse = stoi(ligne.substr(ligne.find(':')+1));
    }

    getline(ifs, ligne);
    clef = ligne.substr(0, ligne.find(':'));
    mat.resize(nbligne);
    if (clef == "grille") {
        for (char i=0; i < nbligne; ++i) {
            getline(ifs, ligne);
            ligne = ligne.substr(2);
            unsigned j = 0;
            while (j < ligne.size()){
                if (ligne[j]=='#') ligne[j] = kMur;
                if (ligne[j]==' ') ligne[j] = kVide;
                mat[i].push_back(ligne[j]);
                ++j;
            }
        }
    }

    mat[posJoueur1.ordonnee][posJoueur1.abscisse] = kSymboleJoueur1;
    mat[posJoueur2.ordonnee][posJoueur2.abscisse] = kSymboleJoueur2;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = kSymboleArrivee;
    ifs.close();


    if (posJoueur1.ordonnee < 0 || posJoueur1.ordonnee > mat.size()-1 || posJoueur1.abscisse < 0 || posJoueur1.abscisse > mat[0].size()-1) return false;
    else if (mat[posJoueur1.ordonnee][posJoueur1.abscisse]==kMur) return false;
    else if (posDrapeau.ordonnee < 0 || posDrapeau.ordonnee > mat.size()-1 || posDrapeau.abscisse < 0 || posDrapeau.abscisse > mat[0].size()-1) return false;
    else if (nbligne < 5 || nbColumn < 5 || nbligne % 2 == 0 || nbColumn % 2 == 0) return false;
    else return true;
}

void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes) {
    // 1. Initialiser toute la grille avec des murs
    labyrinthe.assign(nbLignes, ligne(nbColonnes, kMur));

    // Moteur aléatoire standard
    std::random_device generateurMateriel;
    std::mt19937 moteurAleatoire(generateurMateriel());

    // Déplacements cardinaux (haut, bas, gauche, droite) de 2 cases
    const int deltaOrdonnee[4] = {-2, 2, 0, 0};
    const int deltaAbscisse[4] = {0, 0, -2, 2};

    // 2. Point de départ pour creuser (abscisse = 1, ordonnee = 1)
    position depart = {1, 1};
    labyrinthe[depart.ordonnee][depart.abscisse] = kVide;

    std::stack<position> pile;
    pile.push(depart);

    // 3. Boucle principale de retour sur trace (Backtracking)
    while (!pile.empty()) {
        position actuelle = pile.top();
        std::vector<int> directions = {0, 1, 2, 3};
        std::shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleOrdonnee = static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir];
            int nouvelleAbscisse = static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir];

            // Si la case à distance 2 est valide et n'a pas encore été visitée (est un mur)
            if (estValide(nouvelleOrdonnee, nouvelleAbscisse, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleOrdonnee][nouvelleAbscisse] == kMur) {

                unsigned murOrdonnee = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir] / 2);
                unsigned murAbscisse = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir] / 2);

                // Abattre le mur intermédiaire
                labyrinthe[murOrdonnee][murAbscisse] = kVide;

                // Ouvrir la nouvelle case
                position suivante = {
                    static_cast<unsigned>(nouvelleAbscisse),
                    static_cast<unsigned>(nouvelleOrdonnee)
                };
                labyrinthe[suivante.ordonnee][suivante.abscisse] = kVide;

                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        // Si aucune direction n'est possible, on dépile
        if (!aAvance) {
            pile.pop();
        }
    }

    // 4. Placer l'entrée (E) en haut et la sortie (S) en bas
    labyrinthe[0][1] = kSymboleJoueur1;

    // Cherche un passage ouvert sur l'avant-dernière ligne pour percer la sortie
    for (int col = static_cast<int>(nbColonnes) - 2; col >= 1; --col) {
        if (labyrinthe[nbLignes - 2][col] == kVide) {
            labyrinthe[nbLignes - 1][col] = kSymboleArrivee;
            break;
        }
    }
}
