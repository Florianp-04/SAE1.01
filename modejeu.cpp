#include <iostream>
#include <modejeu.h>
#include <type.h>
#include <jeu.h>
#include <affichage.h>
#include <menu.h>

unsigned short modeAlea () {
    matrice2D matriceJeu;
    position joueur;
    position drapeau;
    unsigned lSize;
    unsigned cSize;
    unsigned short nbCoup;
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
        move = getch();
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