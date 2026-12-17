#include "niveau.h"
#include "modejeu.h"
#include "type.h"

bool niveau1(std::vector <unsigned short> & tabNbCoup) {
    if (modeFichierCharge("../../modeCampagneMap/niveau1.yaml", tabNbCoup)){
        return true;
    }
    return false;
}

bool niveau2(std::vector <unsigned short> & tabNbCoup) {
    if (modeFichierCharge("../../modeCampagneMap/niveau2.yaml", tabNbCoup)){
        return true;
    }
}

bool niveau3(std::vector <unsigned short> & tabNbCoup) {
    if(modeFichierCharge("../../modeCampagneMap/niveau3.yaml", tabNbCoup)){
        return true;
    }
    return false;
}

bool niveau4(std::vector <unsigned short> & tabNbCoup) {
    if (modeFichierCharge("../../modeCampagneMap/niveau4.yaml", tabNbCoup)){
        return true;
    }
    return false;
}

bool niveau5(std::vector <unsigned short> & tabNbCoup) {
    if (modeFichierCharge("../../modeCampagneMap/niveau5.yaml", tabNbCoup)){
        return true;
    }
    return false;
}

bool niveau6(std::vector <unsigned short> & tabNbCoup) {
    if (modeFichierCharge("../../modeCampagneMap/niveau6.yaml", tabNbCoup)){
        return true;
    }
    return false;
}

bool niveau7(std::vector <unsigned short> & tabNbCoup) {
    if (modeFichierCharge("../../modeCampagneMap/niveau7.yaml", tabNbCoup)){
        return true;
    }
    return false;
}

bool niveau8(std::vector <unsigned short> & tabNbCoup) {

}

bool niveau9(std::vector <unsigned short> & tabNbCoup) {

}
