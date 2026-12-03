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
        modejeu.cpp

HEADERS += \
    affichage.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    menu.h \
    modejeu.h \
    type.h
