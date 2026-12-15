#pragma once
#include "BoardGame_Framework.h"
using namespace bgf;

struct XO5 : Board<char> {
    XO5();
    bool update_board(const Move<char>& m) override;
    int count(char s) const;
    int diff(const Player<char>& p) const;
    bool is_win(const Player<char>& p) const override;
    bool is_lose(const Player<char>& p) const override;
    bool is_draw(const Player<char>& p) const override;
    std::vector<Move<char>> get_valid_moves(char s) const override;
};
