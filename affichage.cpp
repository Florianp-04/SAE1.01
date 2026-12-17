bool tableauDesScores() {
    std::ifstream ifs;
    std::string ligne;
    std::vector <std::string> clef;
    std::vector <int> val;
    ifs.open("../../save/scores.yaml");
    if (!ifs.is_open()) {
        return false;
    }
    while (true) {
        getline(ifs, ligne);
        if (ifs.eof()) break;
        clef.push_back(ligne.substr(0, ligne.find(':')));
        val.push_back(std::stoi(ligne.substr(ligne.find(':')+1)));
    }
    for (int i = 0; i < val.size() - 1; ++i) {
        int Min = i;

        for (int j = i + 1; j < val.size(); ++j) {
            if (val[j] < val[Min]) {
                Min = j;
            }
        }
        if (Min != i) {
            int echange;
            std::string echan;
            echange = val[i];
            val[i] = val[Min];
            val[Min] = echange;

            echan = clef[i];
            clef[i] = clef[Min];
            clef[Min] = echan;
        }
    }
    int i = 0;
    while (i<clef.size() && i < 10) {
        std::cout << i+1 << " : " << clef[i] << "  \t -----> " << val[i] << " coups" << std::endl << std::endl;
        ++i;
    }
    return true;
}
