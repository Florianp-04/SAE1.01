#include "niveau.h"
#include "modejeu.h"

bool niveau1(std::vector <unsigned short> & tabNbCoup) {
    unsigned niveau = 1;
    if (modeFichierCharge("../../modeCampagneMap/niveau1.yaml", tabNbCoup, niveau)){
        return true;
    }
    return false;
}

bool niveau2(std::vector <unsigned short> & tabNbCoup) {
    unsigned niveau = 2;
    if (modeFichierCharge("../../modeCampagneMap/niveau2.yaml", tabNbCoup, niveau)){
        return true;
    }
    return false;
}

bool niveau3(std::vector <unsigned short> & tabNbCoup) {
    unsigned niveau = 3;
    if(modeFichierCharge("../../modeCampagneMap/niveau3.yaml", tabNbCoup, niveau)){
        return true;
    }
    return false;
}

bool niveau4(std::vector <unsigned short> & tabNbCoup) {
    unsigned niveau = 4;
    if (modeFichierCharge("../../modeCampagneMap/niveau4.yaml", tabNbCoup, niveau)){
        return true;
    }
    return false;
}

bool niveau5(std::vector <unsigned short> & tabNbCoup) {
    unsigned niveau = 5;
    if (modeFichierCharge("../../modeCampagneMap/niveau5.yaml", tabNbCoup, niveau)){
        return true;
    }
    return false;
}

bool niveau6(std::vector <unsigned short> & tabNbCoup) {
    unsigned niveau = 6;
    if (modeFichierCharge("../../modeCampagneMap/niveau6.yaml", tabNbCoup, niveau)){
        return true;
    }
    return false;
}

bool niveau7(std::vector <unsigned short> & tabNbCoup) {
    unsigned niveau = 7;
    if (modeFichierCharge("../../modeCampagneMap/niveau7.yaml", tabNbCoup, niveau)){
        return true;
    }
    return false;
}

bool niveau8(std::vector <unsigned short> & tabNbCoup) {
    unsigned niveau = 8;
    if (modeFichierCharge("../../modeCampagneMap/niveau8.yaml", tabNbCoup, niveau)){
        return true;
    }
    return false;
}

bool niveau9(std::vector <unsigned short> & tabNbCoup) {
    unsigned niveau = 9;
    if (modeFichierCharge("../../modeCampagneMap/niveau9.yaml", tabNbCoup, niveau)){
        return true;
    }
    return false;
}
