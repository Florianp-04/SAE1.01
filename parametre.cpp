#include <fstream>
#include "parametre.h"
#include <map>
#include <string>
#include <fstream>



std::map<std::string, char> fonctionParametre() {
    std::ifstream ifs;
    std::string ligne;
    std::map<std::string, char> reglage = {{"kHaut", 'z'},
                                            {"kBas", 's'},
                                           {"kDroite", 'd'},
                                           {"kGauche", 'q'},
                                           {"kHautP2", 'i'},
                                           {"kBasP2", 'k'},
                                           {"kDroiteP2", 'j'},
                                           {"kGaucheP2", 'l'}};
    std::string clef;

    ifs.open("../../parametre/parametre.yaml");
    if (!ifs.is_open()) {
        return reglage;
    }

    while (true) {
        getline(ifs, ligne);
        clef = ligne.substr(0, ligne.find(':'));
        if (clef == "kHaut")  reglage["kHaut"] = ligne[(ligne.find(':')+1)];
        else if (clef == "kBas") reglage["kBas"] = ligne[(ligne.find(':')+1)];
        else if (clef == "kDroite") reglage["kDroite"] = ligne[(ligne.find(':')+1)];
        else if (clef == "kGauche") reglage["kGauche"] = ligne[(ligne.find(':')+1)];
        else if (clef == "kHautP2") reglage["kHautP2"] = ligne[(ligne.find(':')+1)];
        else if (clef == "kBasP2") reglage["kBasP2"] = ligne[(ligne.find(':')+1)];
        else if (clef == "kDroiteP2") reglage["kDroiteP2"] = ligne[(ligne.find(':')+1)];
        else if (clef == "kGaucheP2") reglage["kGaucheP2"] = ligne[(ligne.find(':')+1)];
        else if (clef == "fin") break;
    }

    return reglage;
}
