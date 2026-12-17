QT += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = Assignment_3_GUI
TEMPLATE = app

SOURCES += \
    gui_main.cpp \
    NumericalGame.cpp \
    MemoryTTT.cpp \
    SUS_Game.cpp \
    FourInARow_Game.cpp \
    FourByFourTTT.cpp \
    PyramidTTT.cpp \
    InfinityTTT.cpp \
    DiamondTTT.cpp \
    FiveByFive_Game.cpp \
    MisereTTT.cpp \
    WordTicTacToe_Game.cpp

HEADERS += \
    BoardGame_Framework.h \
    NumericalGame.h \
    MemoryTTT.h \
    SUS_Game.h \
    FourInARow_Game.h \
    FourByFourTTT.h \
    PyramidTTT.h \
    InfinityTTT.h \
    DiamondTTT.h \
    FiveByFive_Game.h \
    MisereTTT.h \
    WordTicTacToe_Game.h

dic_file.files = $$PWD/dic.txt
dic_file.path = $$OUT_PWD
COPIES += dic_file