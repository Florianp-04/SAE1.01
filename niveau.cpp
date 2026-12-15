#include "niveau.h"
#include "modejeu.h"
#include "type.h"

void niveau1() {
    modeFichierCharge("../../modeCampagneMap/niveau1.yaml");
}

void niveau2() {
    modeFichierCharge("../../modeCampagneMap/niveau2.yaml");
}

void niveau3() {
    modeFichierCharge("../../modeCampagneMap/niveau3.yaml");
}

void niveau4() {
    modeFichierCharge("../../modeCampagneMap/niveau4.yaml");
}

void niveau5() {

}

void niveau6() {

}

void niveau7() {

}

void niveau8() {

}

void niveau9() {

}#include <niveau.h>
#include <modejeu.h>
#include <type.h>

void niveau1() {
    position portailDep {0, 0};
    position portailArr {0, 0};
    position cle {0, 0};
    position garde {0, 0};
    position ceinture {0, 0};
    chargementFichierCamp("../../modeCampagneMap/niveau1.yaml", portailDep, portailArr, cle, garde, ceinture);
}

void niveau2() {
    position portailDep {0, 0};
    position portailArr {0, 0};
    position cle {0, 0};
    position garde {0, 0};
    position ceinture {0, 0};
    chargementFichierCamp("../../modeCampagneMap/niveau2.yaml", portailDep, portailArr, cle, garde, ceinture);
}

void niveau3() {
    position portailDep {1, 1};
    position portailArr {1, 1};
    position cle {0, 0};
    position garde {0, 0};
    position ceinture {0, 0};
    chargementFichierCamp("../../modeCampagneMap/niveau3.yaml", portailDep, portailArr, cle, garde, ceinture);
}

void niveau4() {

}

void niveau5() {

}

void niveau6() {

}

void niveau7() {

}

void niveau8() {

}

void niveau9() {

}
