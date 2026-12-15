cmake_minimum_required(VERSION 3.20)
project(Assignment_3_Games_)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Assignment_3_Games_
        main.cpp
        NumericalGame.cpp
        MemoryTTT.cpp
        SUS_Game.cpp
        FourInARow_Game.cpp
        FourByFourTTT.cpp
        PyramidTTT.cpp
        InfinityTTT.cpp
        DiamondTTT.cpp
        FiveByFive_Game.cpp
        MisereTTT.cpp
        WordTicTacToe_Game.cpp
)