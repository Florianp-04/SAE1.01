#include "type.h"
#include <string>
#ifndef LABYRINTHE_H
#define LABYRINTHE_H


void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes);
bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);
bool initJeuFichier (const std::string & nomFichier,
                    matrice2D & mat,
                    position & posJoueur,
                    position & posDrapeau,
                    std::vector <position> & posPortailDep,
                    std::vector <position> & posPortailArr,
                    position & posCle,
                    std::vector <position> & posGarde,
                    position & posCeinture);
bool initJeuFichier2Joueurs (const std::string & nomFichier, matrice2D & mat, position & posJoueur1, position & posJoueur2, position & posDrapeau);

#endif // LABYRINTHE_H

