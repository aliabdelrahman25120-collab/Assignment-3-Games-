#pragma once

#include "BoardGame_Framework.h"
#include <set>

class NumericalBoard : public bgf::Board<int> {
private:
    std::set<int> used_numbers;

    bool valid_number_now(int num) const;
    bool sum_15(int a, int b, int c) const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players();
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};