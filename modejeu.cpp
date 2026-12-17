#include <iostream>
#include <vector>
#include "modejeu.h"
#include "type.h"
#include "jeu.h"
#include "affichage.h"
#include "menu.h"
#include "labyrinthe.h"
#include "niveau.h"
#include <fstream>

unsigned short foncNbCoup (std::vector <unsigned short> tabNbCoup) {
    unsigned short nbCoup = 0;
    for (int i = 0; i < tabNbCoup.size(); ++i){
        std::cout << std::endl << tabNbCoup[i] << std::endl;
        nbCoup = nbCoup + tabNbCoup[i];
    }
    return nbCoup;
}

unsigned short modeAlea () {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;
    std::vector <position> posPortailDep;
    std::vector <position> posPortailArr;


    unsigned lSize;
    unsigned cSize;
    unsigned short nbCoup (0);
    char move;
    unsigned short end;

    clearScreen();
    couleur(kMagenta);
    std::cout << "---------------------------" << std::endl;
    couleur(kBleu);
    std::cout << "Dimensionnement de votre carte" << std::endl;
    couleur(kMagenta);
    std::cout << "---------------------------" << std::endl;
    couleur(kReset);
    std::cout << "Nombre du ligne : ";
    std::cin >> lSize;
    std::cout << "Nombre de colonne : ";
    std::cin >> cSize;

    initMat (matriceJeu, lSize, cSize, joueur, drapeau);
    clearScreen();
    afficheMatrice2D(matriceJeu);

    while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
        move = std::tolower(getch());
        if (move == 'b') break;
        bougeJeton(matriceJeu, move, joueur, posPortailDep, posPortailArr, nbCoup);
    }

    while (true) {
        clearScreen();
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kBleu);
        std::cout << "Résultat de votre partie" << std::endl;
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kReset);
        std::cout << "Taille de la carte -> " << lSize << " sur " << cSize << std::endl;
        std::cout << "Nombre de coup -> " << nbCoup << std::endl;
        std::cout << "Temps écoulé -> " << std::endl;
        std::cout << "---------------------------" << std::endl;
        std::cout << "Appuyez sur un chiffre pour retourner au menu de jeu" << std::endl;
        end = getch();
        if (isdigit(end)) {
            break;
        }
    }

    return nbCoup;
}

unsigned short modeFichierCharge (const std::string nomFichier, std::vector <unsigned short> & tabNbCoup) {

    matrice2D matriceJeu;
    position joueur, drapeau, posCle, posCeinture;
    std::vector <position> posPortailDep, posPortailArr, posGarde;

    int fin = 0;
    char move;
    unsigned short end;
    unsigned short nbCoup = 0;
    bool jeu;

    clearScreen();

    jeu = initJeuFichier(nomFichier, matriceJeu, joueur, drapeau, posPortailDep, posPortailArr, posCle, posGarde, posCeinture);
    std::vector <int> direction (posGarde.size(),0);
    clearScreen();
    if (jeu) {
        afficheMatrice2D(matriceJeu);
        while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
            for (int i =0; i < posGarde.size();++i){
                if (joueur.abscisse==posGarde[i].abscisse && joueur.ordonnee==posGarde[i].ordonnee) fin = 1;
            }
            if (fin == 1) break;
            move = std::tolower(getch());
            bougeJeton(matriceJeu, move, joueur, posPortailDep, posPortailArr, nbCoup);
            if (posGarde[0].ordonnee != 0 && posGarde[0].abscisse != 0) {
                deplacementMob(matriceJeu,posGarde,direction);
            }

        }
        if (fin == 0) {
            while (true) {
                clearScreen();
                couleur(kMagenta);
                std::cout << "---------------------------" << std::endl;
                couleur(kBleu);
                std::cout << "Résultat de votre partie" << std::endl;
                couleur(kMagenta);
                std::cout << "---------------------------" << std::endl;
                couleur(kReset);
                //std::cout << "Taille de la carte -> " << lSize << " sur " << cSize << std::endl;
                std::cout << "Nombre de coup -> " << nbCoup << std::endl;
                std::cout << "Temps écoulé -> " << std::endl;
                std::cout << "---------------------------" << std::endl;
                std::cout << "Appuyez sur un chiffre pour retourner au menu de jeu" << std::endl;
                end = getch();
                if (isdigit(end)) {
                    break;
                }
            }
            tabNbCoup.push_back(nbCoup);
        }
        else {
            while (true) {
                clearScreen();
                couleur(kMagenta);
                std::cout << "---------------------------" << std::endl;
                couleur(kBleu);
                std::cout << "Vous avez perdu" << std::endl;
                couleur(kMagenta);
                std::cout << "---------------------------" << std::endl;
                couleur(kReset);
                //std::cout << "Taille de la carte -> " << lSize << " sur " << cSize << std::endl;
                std::cout << "Nombre de coup -> " << nbCoup << std::endl;
                std::cout << "Temps écoulé -> " << std::endl;
                std::cout << "---------------------------" << std::endl;
                std::cout << "Appuyez sur un chiffre pour retourner au menu de jeu" << std::endl;
                end = getch();
                if (isdigit(end)) {
                    break;
                }
            }
        }
        return nbCoup;
    }
    else {
        modeAlea();
    }
    return 0;
}

unsigned short modeChoixNiveau() {
    std::vector <unsigned short> tabNbCoup;
    while (true) {
        tabNbCoup.clear();
        unsigned short choice;

        clearScreen();
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kBleu);
        std::cout << "Mode Campagne" << std::endl;
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kReset);
        std::cout << "Choisissez votre niveau" << std::endl;
        std::cout << "1 -> Niveau 1" << std::endl;
        std::cout << "2 -> Niveau 2" << std::endl;
        std::cout << "3 -> Niveau 3" << std::endl;
        std::cout << "4 -> Niveau 4" << std::endl;
        std::cout << "5 -> Niveau 5" << std::endl;
        std::cout << "6 -> Niveau 6" << std::endl;
        std::cout << "7 -> Niveau 7" << std::endl;
        std::cout << "8 -> Niveau 8" << std::endl;
        std::cout << "9 -> Niveau 9" << std::endl;
        couleur(kRouge);
        std::cout << "0 -> Retour" << std::endl;
        couleur(kReset);

        choice = getchc() - 48;
        if (choice == 1) {
            niveau1(tabNbCoup);
        }else if (choice == 2) {
            niveau2(tabNbCoup);
        }else if (choice == 3) {
            niveau3(tabNbCoup);
        }else if (choice == 4) {
            niveau4(tabNbCoup);
        }else if (choice == 5) {
            niveau5(tabNbCoup);
        }else if (choice == 6) {
            niveau6(tabNbCoup);
        }else if (choice == 7) {
            niveau7(tabNbCoup);
        }else if (choice == 8) {
            niveau8(tabNbCoup);
        }else if (choice == 9) {
            niveau9(tabNbCoup);
        }else if (choice == 0) {
            break;
        }
    }
    return 0;
}

unsigned short modeCamp() {
    std::vector <unsigned short> tabNbCoup;
    int compteur = 1;
    unsigned short choice, nbCoup;
    std::ofstream ofs;
    std::string nom;

    while (true) {
        clearScreen();
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kBleu);
        std::cout << "Mode Campagne" << std::endl;
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kReset);
        std::cout << "appuyer sur une touche pour entrer dans le monde 1" << std::endl;
        couleur(kRouge);
        std::cout << "0 -> Quitter le mode CAMPAGNE" << std::endl;
        couleur(kReset);

        choice = getchc() - 48;
        break;
    }

    if (choice != 0) {
        while (compteur != 10) {
            if (compteur == 1) niveau1(tabNbCoup);
            else if (compteur == 2) {
                niveau2(tabNbCoup);
                std::cout << "gros caca qui pue" << std::endl;
            }
            else if (compteur == 3) niveau3(tabNbCoup);
            else if (compteur == 4) niveau4(tabNbCoup);
            else if (compteur == 5) niveau5(tabNbCoup);
            else if (compteur == 6) niveau6(tabNbCoup);
            else if (compteur == 7) niveau7(tabNbCoup);
            else if (compteur == 8) niveau8(tabNbCoup);
            else if (compteur == 9) niveau9(tabNbCoup);
            nbCoup = foncNbCoup(tabNbCoup);
            clearScreen();
            couleur(kMagenta);
            std::cout << "---------------------------" << std::endl;
            couleur(kBleu);
            std::cout << "Mode Campagne" << std::endl;
            couleur(kMagenta);
            std::cout << "---------------------------" << std::endl;
            couleur(kReset);
            std::cout << "total de coup : " << nbCoup << std::endl << std::endl;
            if (compteur < 4) {
                std::cout << "Appuyer sur une touche pour entrer dans le monde " << compteur+1 << std::endl;
            }
            if (compteur == 1) {
                ofs.open("../../save/scores.yaml", std::ios::app);
                std::cout << "Entrez votre nom dans le classement : " << compteur+1 << std::endl;
                std::cin >> nom;
                ofs << nom << ':' << nbCoup << std::endl;
                clearScreen();
                couleur(kMagenta);
                std::cout << "---------------------------" << std::endl;
                couleur(kBleu);
                std::cout << "CLASSEMENT JOUEURS" << std::endl;
                couleur(kMagenta);
                std::cout << "---------------------------" << std::endl;
                tableauDesScores();
            }
            couleur(kRouge);
            std::cout << "0 -> Quitter le mode CAMPAGNE" << std::endl;
            couleur(kReset);
            choice = getchc() - 48;
            if (choice == 0) break;
            compteur ++;
        }
    }
    return 0;
}

unsigned short mode2Joueurs (const std::string nomFichier) {
    matrice2D matriceJeu;
    position joueur1;
    position joueur2;
    position drapeau;
    char move;
    unsigned short end;
    bool jeu;

    clearScreen();

    jeu = initJeuFichier2Joueurs(nomFichier, matriceJeu, joueur1, joueur2, drapeau);
    clearScreen();
    if (jeu) {
        unsigned short nbCoup (0);
        afficheMatrice2D(matriceJeu);
        /*while (joueur1.abscisse != drapeau.abscisse || joueur1.ordonnee != drapeau.ordonnee) {

        }*/
        while (true) {

            move = std::tolower(getch());
            bougeJeton2Joueurs(matriceJeu, move, joueur1, joueur2, nbCoup);
            if (joueur1.abscisse == drapeau.abscisse && joueur1.ordonnee == drapeau.ordonnee) {
                break;
            }else if (joueur1.ordonnee == joueur2.ordonnee && joueur1.abscisse == joueur2.abscisse) {
                break;
            }
        }

        while (true) {
            clearScreen();
            couleur(kMagenta);
            std::cout << "---------------------------" << std::endl;
            couleur(kBleu);
            std::cout << "Résultat de votre partie" << std::endl;
            couleur(kMagenta);
            std::cout << "---------------------------" << std::endl;
            couleur(kReset);
            //std::cout << "Taille de la carte -> " << lSize << " sur " << cSize << std::endl;
            std::cout << "Nombre de coup -> " << nbCoup << std::endl;
            std::cout << "Temps écoulé -> " << std::endl;
            std::cout << "---------------------------" << std::endl;
            std::cout << "Appuyez sur un chiffre pour retourner au menu de jeu" << std::endl;
            end = getch();
            if (isdigit(end)) {
                break;
            }
        }
        return nbCoup;
    }else {
        modeAlea();
    }



    return 0;
}
