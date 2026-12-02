TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        affichage.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        main.cpp

HEADERS += \
    affichage.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    type.h
