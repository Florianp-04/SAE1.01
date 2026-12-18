TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt
QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

SOURCES += \
        affichage.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        main.cpp \
        menu.cpp \
        modejeu.cpp \
        niveau.cpp \
        parametre.cpp \
        regle.cpp

HEADERS += \
    affichage.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    menu.h \
    modejeu.h \
    niveau.h \
    parametre.h \
    regle.h \
    type.h
