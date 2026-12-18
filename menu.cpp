#include <iostream>
#include <menu.h>
#include "jeu.h"
#include <termios.h>
#include <unistd.h>
#include "affichage.h"
#include "modejeu.h"
#include "regle.h"
#include "constantes.h"

char getchc() {
    unsigned buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
}

void menuJouer() {
    while (true) {
        unsigned short choice;
        std::vector <unsigned short> tabNbCoup;
        int niveau {1};

        clearScreen();
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kBleu);
        std::cout << "Choisissez votre mode de jeu" << std::endl;
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kReset);
        std::cout << "Veuillez entrer le chiffre associé pour faire votre choix" << std::endl;
        std::cout << "1 -> Mode aléatoire" << std::endl;
        std::cout << "2 -> Mode campagne" << std::endl;
        std::cout << "3 -> Mode chargement de fichier" << std::endl;
        std::cout << "4 -> Mode 2 joueurs" << std::endl;
        std::cout << "5 -> Mode Choix niveau" << std::endl;
        couleur(kRouge);
        std::cout << "0 -> Retour" << std::endl;
        couleur(kReset);

        choice = getchc() - 48;

        if (choice == 1) {
            modeAlea();
        }else if (choice == 2){
            modeCamp();
        }else if (choice == 3) {
            modeFichierCharge("../../modeChargementFichier/map.yaml", tabNbCoup, niveau);
        }else if (choice == 4) {
            mode2Joueurs("../../mode2JoueursMap/map.yaml");
        }else if (choice == 5) {
            modeChoixNiveau();
        }else if (choice == 0) {
            break;
        }
    }
}

void menuRegle() {
    unsigned once (0);
    while (true) {
        unsigned short choice;

        if (once == 0) {
            page("../../regle/reglep1.txt");
            once = 1;
        }


        choice = getchc() - 48;

        if ( choice == 1) {
            page("../../regle/reglep1.txt");
        }else if ( choice == 2) {
            page("../../regle/reglep2.txt");
        }else if ( choice == 3) {
            page("../../regle/reglep3.txt");
        }else if ( choice == 4) {
            page("../../regle/reglep4.txt");
        }else if ( choice == 5) {
            page("../../regle/reglep5.txt");
        }else if ( choice == 6) {
            page("../../regle/reglep6.txt");
        }else if ( choice == 7) {
            page("../../regle/reglep7.txt");
        }else if ( choice == 0) {
            break;
        }

    }
}

void menuClassment() {
    while (true) {
        unsigned choice (0);
        clearScreen();
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kBleu);
        std::cout << "CLASSEMENT JOUEURS" << std::endl;
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kReset);
        tableauDesScores();
        couleur(kRouge);
        std::cout << "0 -> Quitter" << std::endl;
        couleur(kReset);
        choice = getchc() - 48;
        if (choice == 0) break;
    }
}

void menu() {
    while (true) {
        unsigned short choice;

        clearScreen();
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kBleu);
        std::cout << "Bienvenue !!" << std::endl;
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kReset);
        std::cout << "Veuillez entrer le chiffre associé pour faire votre choix" << std::endl;
        std::cout << "1 -> Jouer" << std::endl;
        std::cout << "2 -> Règles" << std::endl;
        std::cout << "3 -> Paramètres" << std::endl;
        std::cout << "4 -> Classement" << std::endl;
        couleur(kRouge);
        std::cout << "0 -> Quitter" << std::endl;
        couleur(kReset);
        std::cout << parametre.at("kHaut") << std::endl;

        choice = getchc() - 48;

        if ( choice == 1) {
            menuJouer();
        }else if (choice == 2) {
            menuRegle();
        }else if (choice == 4) {
            menuClassment();
        }else if ( choice == 0) {
            break;
        }

    }
}
