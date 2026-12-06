#include "NumericalGame.h"

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0) {}

bool NumericalBoard::valid_number_now(int num) const {
    if (num < 1 || num > 9) return false;
    if (used_numbers.count(num) > 0) return false;

    bool player1_turn = (n_moves % 2 == 0);
    if (player1_turn) {
        return (num % 2 == 1);
    }
    return (num % 2 == 0);
}

bool NumericalBoard::sum_15(int a, int b, int c) const {
    return (a != 0 && b != 0 && c != 0) && (a + b + c == 15);
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0) {
        return false;
    }
    if (!valid_number_now(num)) {
        return false;
    }

    board[x][y] = num;
    used_numbers.insert(num);
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    for (int i = 0; i < 3; ++i) {
        if (sum_15(board[i][0], board[i][1], board[i][2])) return true;
        if (sum_15(board[0][i], board[1][i], board[2][i])) return true;
    }

    if (sum_15(board[0][0], board[1][1], board[2][2])) return true;
    if (sum_15(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return (n_moves == 9) && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    bool want_odd = (symbol % 2 == 1); // 1 -> Player 1 (Odd), 2 -> Player 2 (Even)

    for (int num = (want_odd ? 1 : 2); num <= 9; num += 2) {
        if (used_numbers.count(num) == 0) {
            for (int i = 0; i < rows; ++i) {
                for (int j = 0; j < columns; ++j) {
                    if (board[i][j] == 0) {
                        moves.emplace_back(i, j, num);
                    }
                }
            }
        }
    }
    return moves;
}

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int id_symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = this->prompt_player_name(label);
        bgf::PlayerType type = this->prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            return std::make_shared<bgf::RandomPlayer<int>>(name, id_symbol);
        }
        return std::make_shared<bgf::Player<int>>(name, id_symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    std::cout << player.get_name() << " -> enter row (0-2), col (0-2), and number: ";
    if (!(std::cin >> x >> y >> num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<int>(x, y, num);
}