#include <regle.h>
#include <string>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <affichage.h>

void page(const std::string nomFichier) {

    std::ifstream page;
    page.open(nomFichier);
    if (!page.is_open()) {
        std::cout << "erreur d'ouverture" << std::endl;
    }
    std::string ligneStr;
    clearScreen();
    while (true) {
        getline(page, ligneStr);
        if (!page.eof()) {
            std::cout << ligneStr << std::endl;
        }else {
            break;
        }
    }
}


