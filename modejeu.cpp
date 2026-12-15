#include <iostream>
#include <vector>
#include "modejeu.h"
#include "type.h"
#include "jeu.h"
#include "affichage.h"
#include "menu.h"
#include "labyrinthe.h"
#include "niveau.h"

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

unsigned short modeFichierCharge (const std::string nomFichier) {

    matrice2D matriceJeu;
    position joueur, drapeau, posCle, posCeinture;
    std::vector <position> posPortailDep, posPortailArr, posGarde;


    char move;
    unsigned short end;
    bool jeu;

    clearScreen();

    jeu = initJeuFichier(nomFichier, matriceJeu, joueur, drapeau, posPortailDep, posPortailArr, posCle, posGarde, posCeinture);
    clearScreen();
    if (jeu) {
        unsigned short nbCoup (0);
        afficheMatrice2D(matriceJeu);
        while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
            move = std::tolower(getch());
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

unsigned short chargementFichierCamp (const std::string nomFichier,
                                     std::vector <position> & portailDep,
                                     std::vector <position> & portailArr,
                                     position & cle,
                                     std::vector <position> & garde,
                                     position & ceinture) {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;

    char move;
    unsigned short end;
    bool jeu;

    clearScreen();

    jeu = initJeuFichier(nomFichier, matriceJeu, joueur, drapeau, portailDep, portailArr, cle, garde, ceinture);
    clearScreen();
    if (jeu) {
        unsigned short nbCoup (0);
        afficheMatrice2D(matriceJeu);
        while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
            move = std::tolower(getch());
            bougeJeton(matriceJeu, move, joueur, portailDep, portailArr, nbCoup);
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

unsigned short modeCamp() {
    while (true) {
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
            niveau1();
        }else if (choice == 2) {
            niveau2();
        }else if (choice == 3) {
            niveau3();
        }else if (choice == 4) {
            niveau4();
        }else if (choice == 5) {
            niveau5();
        }else if (choice == 6) {
            niveau6();
        }else if (choice == 7) {
            niveau7();
        }else if (choice == 8) {
            niveau8();
        }else if (choice == 9) {
            niveau9();
        }else if (choice == 0) {
            break;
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
}#include <iostream>
#include "modejeu.h"
#include "type.h"
#include "jeu.h"
#include "affichage.h"
#include "menu.h"
#include "labyrinthe.h"
#include "niveau.h"

unsigned short modeAlea () {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;
    position posPortailDep;
    position posPortailArr;
    posPortailDep.abscisse = 0;
    posPortailArr.abscisse = 0;
    posPortailDep.ordonnee = 0;
    posPortailArr.ordonnee = 0;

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

unsigned short modeFichierCharge (const std::string nomFichier) {

    matrice2D matriceJeu;
    position joueur;
    position drapeau;
    position posPortailDep;
    position posPortailArr;

    char move;
    unsigned short end;
    bool jeu;

    clearScreen();

    jeu = initJeuFichier(nomFichier, matriceJeu, joueur, drapeau);
    clearScreen();
    if (jeu) {
        unsigned short nbCoup (0);
        afficheMatrice2D(matriceJeu);
        while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
            move = std::tolower(getch());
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

unsigned short chargementFichierCamp (const std::string nomFichier,
                                     position & portailDep,
                                     position & portailArr,
                                     position & cle,
                                     position & garde,
                                     position & ceinture) {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;
    position posPortailDep;
    position posPortailArr;

    char move;
    unsigned short end;
    bool jeu;

    clearScreen();

    jeu = initJeuFichierCamp(nomFichier, matriceJeu, joueur, drapeau, portailDep, portailArr, cle, garde, ceinture);
    clearScreen();
    if (jeu) {
        unsigned short nbCoup (0);
        afficheMatrice2D(matriceJeu);
        while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
            move = std::tolower(getch());
            bougeJeton(matriceJeu, move, joueur, portailDep, portailArr, nbCoup);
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

unsigned short modeCamp() {
    while (true) {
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
            niveau1();
        }else if (choice == 2) {
            niveau2();
        }else if (choice == 3) {
            niveau3();
        }else if (choice == 4) {
            niveau4();
        }else if (choice == 5) {
            niveau5();
        }else if (choice == 6) {
            niveau6();
        }else if (choice == 7) {
            niveau7();
        }else if (choice == 8) {
            niveau8();
        }else if (choice == 9) {
            niveau9();
        }else if (choice == 0) {
            break;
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
}#include <iostream>
#include <modejeu.h>
#include <type.h>
#include <jeu.h>
#include <affichage.h>
#include <menu.h>
#include <labyrinthe.h>
#include <niveau.h>

unsigned short modeAlea () {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;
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
        bougeJeton(matriceJeu, move, joueur, nbCoup);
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

unsigned short modeFichierCharge (const std::string nomFichier) {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;
    char move;
    unsigned short end;
    bool jeu;

    clearScreen();

    jeu = initJeuFichier(nomFichier, matriceJeu, joueur, drapeau);
    clearScreen();
    if (jeu) {
        unsigned short nbCoup (0);
        afficheMatrice2D(matriceJeu);
        while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
            move = std::tolower(getch());
            bougeJeton(matriceJeu, move, joueur, nbCoup);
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

unsigned short chargementFichierCamp (const std::string nomFichier,
                                     position & portailDep,
                                     position & portailArr,
                                     position & cle,
                                     position & garde,
                                     position & ceinture) {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;
    char move;
    unsigned short end;
    bool jeu;

    clearScreen();

    jeu = initJeuFichierCamp(nomFichier, matriceJeu, joueur, drapeau, portailDep, portailArr, cle, garde, ceinture);
    clearScreen();
    if (jeu) {
        unsigned short nbCoup (0);
        afficheMatrice2D(matriceJeu);
        while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
            move = std::tolower(getch());
            bougeJetonPortail(matriceJeu, move, joueur, portailDep, portailArr, nbCoup);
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

unsigned short modeCamp() {
    while (true) {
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
            niveau1();
        }else if (choice == 2) {
            niveau2();
        }else if (choice == 3) {
            niveau3();
        }else if (choice == 4) {
            niveau4();
        }else if (choice == 5) {
            niveau5();
        }else if (choice == 6) {
            niveau6();
        }else if (choice == 7) {
            niveau7();
        }else if (choice == 8) {
            niveau8();
        }else if (choice == 9) {
            niveau9();
        }else if (choice == 0) {
            break;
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
