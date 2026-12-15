#pragma once

#include "BoardGame_Framework.h"

class SUSBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    int count_sus_sequences() const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char>
{
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players();
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};