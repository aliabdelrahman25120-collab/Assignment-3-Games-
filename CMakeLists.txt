cmake_minimum_required(VERSION 3.20)
project(Assignment_3_Games_)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(GAME_SOURCES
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

add_executable(Assignment_3_Games_ main.cpp ${GAME_SOURCES})

add_executable(Assignment_3_GUI gui_main.cpp ${GAME_SOURCES})
target_link_libraries(Assignment_3_GUI PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/dic.txt ${CMAKE_CURRENT_BINARY_DIR}/dic.txt COPYONLY)