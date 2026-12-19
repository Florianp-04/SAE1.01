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
#include "constantes.h"

unsigned short foncNbCoup (std::vector <unsigned short> tabNbCoup) {
    unsigned short nbCoup = 0;
    for (size_t i = 0; i < tabNbCoup.size(); ++i){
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
    unsigned niveau;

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
    std::cout << "Niveau de brouillard (1, 2, 3) : ";
    std::cin >> niveau;
    if (niveau <= 1) niveau = 3;
    else if (niveau >= 3) niveau = 1;
    else niveau = 2;

    initMat (matriceJeu, lSize, cSize, joueur, drapeau);
    clearScreen();
    afficheMatrice2D(matriceJeu);

    while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
        move = std::tolower(getch());
        if (move == 'b') break;
        bougeJeton(matriceJeu, move, joueur, posPortailDep, posPortailArr, nbCoup, niveau);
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

bool modeFichierCharge (const std::string nomFichier, std::vector <unsigned short> & tabNbCoup, unsigned & niveau) {
    clearScreen();
    matrice2D matriceJeu;
    position joueur, drapeau, posCle, posCeinture;
    std::vector <position> posPortailDep, posPortailArr, posGarde;

    int fin = 0;
    char move;
    //unsigned short end;
    unsigned short nbCoup = 0;
    bool jeu;

    jeu = initJeuFichier(nomFichier, matriceJeu, joueur, drapeau, posPortailDep, posPortailArr, posCle, posGarde, posCeinture);
    std::vector <int> direction (posGarde.size(),0);
    if (jeu) {
        afficheMatrice2D(matriceJeu);
        while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
            for (size_t i =0; i < posGarde.size();++i){
                if (joueur.abscisse==posGarde[i].abscisse && joueur.ordonnee==posGarde[i].ordonnee) fin = 1;
            }
            if (fin == 1) break;
            move = std::tolower(getch());
            bougeJeton(matriceJeu, move, joueur, posPortailDep, posPortailArr, nbCoup, niveau);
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
                couleur(kCyan);
                std::cout << std::endl << "Appuyer sur une touche pour passer à la suite " << std::endl;
                couleur(kReset);
                getch();
                break;
            }
            tabNbCoup.push_back(nbCoup);
            return true;
        }
        else {
            while (true) {
                clearScreen();
                couleur(kMagenta);
                afficheMatrice2D(matriceJeu);
                couleur(kMagenta);
                std::cout << std::endl << "---------------------------" << std::endl;
                couleur(kBleu);
                std::cout << "Vous avez perdu" << std::endl;
                couleur(kMagenta);
                std::cout << "---------------------------" << std::endl;
                couleur(kReset);
                //std::cout << "Taille de la carte -> " << lSize << " sur " << cSize << std::endl;
                std::cout << "Nombre de coup -> " << nbCoup << std::endl;
                std::cout << "Temps écoulé -> " << std::endl;
                couleur(kMagenta);
                std::cout << "---------------------------" << std::endl;
                getch();
                break;
                return false;
            }
        }
    }
    else {
        modeAlea();
        return true;
    }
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
    bool vie = true;
    std::vector <unsigned short> tabNbCoup;
    int compteur = 0;
    unsigned short choice, nbCoup = 0;
    std::ofstream ofs;
    std::string nom;
    while (compteur != 10) {
        clearScreen();
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kBleu);
        std::cout << "Mode Campagne" << std::endl;
        couleur(kMagenta);
        std::cout << "---------------------------" << std::endl;
        couleur(kJaune);
        if (compteur !=0) std::cout << "Nombre total de coup : " << nbCoup << std::endl << std::endl;
        couleur(kReset);
        if (compteur == 0){
            couleur(kBleu);
            std::cout<< "=============================================================================================" << std::endl;
            std::cout<< "FLORIAN LE CHENAPAN" << std::endl;
            std::cout<< "=============================================================================================" << std::endl;
            couleur(kReset);
            std::cout<< "Moi Florian, grand procrastinateur dormais paisiblement dans mon lit en pensant à tout le temps que je pouvais gaspiller à rien faire. "<< std::endl;
            std::cout<< "C'est à ce moment-là que je me suis rendu compte d'une terrible nouvelle : " << std::endl;
            std::cout<<std::endl;
            couleur(kRouge);
            std::cout<< "LE CONTROLE DE C++ N'EST QUE DANS 8 JOURS !" << std::endl;
            couleur(kReset);
            std::cout<<std::endl;
            std::cout<< "Je n'avais pas encore révisé et je n'avais aucune envie de le faire."<< std::endl;
            std::cout<< "C'est là qu'une brillante idée me vint à l'esprit"<< std::endl;
            std::cout << "Et si au lieu de réviser normalement,"<< std::endl;
            std::cout<<std::endl;
            couleur(kRouge);
            std::cout << "je m'infiltrais dans l'IUT pour y voler LE SUJET ?!!"<< std::endl;
            couleur(kReset);
            std::cout<<std::endl;
            std::cout <<"J'étais très fier de mon idée de génie."<< std::endl;
            std::cout <<"J'avais beau avoir entendu des rumeurs comme quoi l'IUT se transforme en labyrinthe imprenable à la tombée de la nuit, je décide quand même de prendre ce risque"<< std::endl;
            std::cout<<std::endl;
            couleur(kRouge);
            std::cout <<"Tout ça pour la noble cause de la FLEMME DE RÉVISER"<< std::endl;
            couleur(kReset);
            std::cout<<std::endl;
            std::cout << "Mais d'abord il faut que je m'entraîne dans des endroits plus accessibles et que je trouve de l'équipement pour mieux m'infiltrer" << std::endl;
        }

        if (compteur == 1) {
            std::cout << "J'AI BESOIN DE M'ENTRAÎNER" << std::endl;
            std::cout << "Pour m'entraîner, j'ai décidé d'aller voler" << std::endl;
            std::cout << "les clés de voiture chez les voisins." << std::endl;
            std::cout << "Aide-moi à les voler !!!" << std::endl;
        }

        else if (compteur==2) {
            std::cout << "Pour m'introduire dans l'IUT il me faut un déguisement !" << std::endl;
            std::cout << "Aide-moi à m'introduire dans un magasin de vêtements pour voler une cagoule" << std::endl;
        }

        if (compteur < 7) {
            couleur(kCyan);
            std::cout << std::endl << "Appuyer sur une touche pour entrer dans le monde " << compteur+1 << std::endl;
            couleur(kReset);
        }
        couleur(kRouge);
        std::cout << std::endl << "0 -> Quitter le mode CAMPAGNE" << std::endl;
        couleur(kReset);
        choice = getchc()-48;
        if (choice == 0) return 0;
        if (compteur == 1 && vie) vie = niveau1(tabNbCoup);
        else if (compteur == 2 && vie==true) vie = niveau2(tabNbCoup);
        else if (compteur == 3 && vie==true) vie = niveau3(tabNbCoup);
        else if (compteur == 4 && vie==true) vie = niveau4(tabNbCoup);
        else if (compteur == 5 && vie==true) vie = niveau5(tabNbCoup);
        else if (compteur == 6 && vie==true) vie = niveau6(tabNbCoup);
        else if (compteur == 7 && vie==true) vie = niveau7(tabNbCoup);
        //else if (compteur == 8 && vie) vie = niveau8(tabNbCoup);
        //else if (compteur == 9 && vie) vie = niveau9(tabNbCoup);
        else if (vie != true) break;
        nbCoup = foncNbCoup(tabNbCoup);

        if (compteur == 7) {
            clearScreen();
            couleur(kMagenta);
            std::cout << "-----------------------------------------" << std::endl;
            couleur(kBleu);
            std::cout << "\t CLASSEMENT JOUEURS" << std::endl;
            couleur(kMagenta);
            std::cout << "-----------------------------------------" << std::endl;
            ofs.open("../../save/scores.yaml", std::ios::app);
            couleur(kReset);
            std::cout << std::endl << "Entrez votre nom dans le classement : " << std::endl;
            std::cin >> nom;
            ofs << nom << ':' << nbCoup << std::endl;
            clearScreen();
            couleur(kMagenta);
            std::cout << "-----------------------------------------" << std::endl;
            couleur(kBleu);
            std::cout << "\t CLASSEMENT JOUEURS" << std::endl;
            couleur(kMagenta);
            std::cout << "-----------------------------------------" << std::endl;
            couleur(kReset);
            tableauDesScores();
            getchc();
            break;
        }
        compteur ++;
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
