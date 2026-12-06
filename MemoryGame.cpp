#include "MemoryTicTacToe.h"

namespace bgf {


    MemoryTTT_Board::MemoryTTT_Board() : Board<char>(3, 3, ' ') {}

    bool MemoryTTT_Board::update_board(const Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y) || board[x][y] != ' ') {
            return false;
        }

        board[x][y] = move.get_symbol();
        n_moves++;
        return true;
    }

    bool MemoryTTT_Board::is_win(const Player<char>& player) const {
        char sym = player.get_symbol();

        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym)
                return true;
            if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym)
                return true;
        }

        if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym)
            return true;
        if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym)
            return true;

        return false;
    }

    bool MemoryTTT_Board::is_draw(const Player<char>& player) const {
        return (n_moves == 9 && !is_win(player));
    }

    std::vector<std::vector<char>> MemoryTTT_Board::get_display_matrix() const {
        Player<char> dummyX("X", 'X', PlayerType::HUMAN);
        Player<char> dummyO("O", 'O', PlayerType::HUMAN);
        bool gameEnded = is_win(dummyX) || is_win(dummyO) || (n_moves == 9);

        if (gameEnded) {
            return board;
        }

        std::vector<std::vector<char>> maskedBoard(3, std::vector<char>(3, ' '));
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] != ' ') {
                    maskedBoard[i][j] = '#';
                }
            }
        }
        return maskedBoard;
    }

    std::vector<Move<char>> MemoryTTT_Board::get_valid_moves(char symbol) const {
        std::vector<Move<char>> valid_moves;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == ' ') {
                    valid_moves.emplace_back(i, j, symbol);
                }
            }
        }
        return valid_moves;
    }


    MemoryTTT_UI::MemoryTTT_UI() : ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<Player<char>>, 2> MemoryTTT_UI::setup_players() {
        std::array<std::shared_ptr<Player<char>>, 2> players;
        char symbols[2] = {'X', 'O'};

        for (int i = 0; i < 2; ++i) {
            std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
            std::string name = prompt_player_name(label);
            PlayerType type = prompt_player_type(label);

            if (type == PlayerType::RANDOM || type == PlayerType::AI) {
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
            } else {
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
            }
        }

        return players;
    }

    std::optional<Move<char>> MemoryTTT_UI::get_human_move(const Player<char>& player) {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-2): ";

        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        return Move<char>(x, y, player.get_symbol());
    }

}