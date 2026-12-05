#include <type.h>

#ifndef LABYRINTHE_H
#define LABYRINTHE_H


void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes);
bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);
bool initJeuFichier (const std::string & nomFichier, matrice2D & mat, position & posJoueur, position & posDrapeau);
bool initJeuFichierCamp (const std::string & nomFichier,
                        matrice2D & mat,
                        position & posJoueur,
                        position & posDrapeau,
                        position & posPortailDep,
                        position & posPortailArr,
                        position & posCle,
                        position & posGarde,
                        position & posCeinture);
bool initJeuFichier2Joueurs (const std::string & nomFichier, matrice2D & mat, position & posJoueur1, position & posJoueur2, position & posDrapeau);

#endif // LABYRINTHE_H

