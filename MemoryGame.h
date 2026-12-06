#pragma once

#include "BoardGame_Framework.h"

namespace bgf {
    class MemoryTTT_Board : public Board<char> {
    public:
        MemoryTTT_Board();

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;

       
        std::vector<std::vector<char>> get_display_matrix() const override;

        
        std::vector<Move<char>> get_valid_moves(char symbol) const override;
    };
    class MemoryTTT_UI : public ConsoleUI<char> {
    public:
        MemoryTTT_UI();

        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    };

}