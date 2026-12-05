#include "NumericalGame.h"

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

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    std::string p1_name = this->prompt_player_name("Player 1 (Odd: 1,3,5,7,9)");
    bgf::PlayerType p1_type = this->prompt_player_type("Player 1");

    std::string p2_name = this->prompt_player_name("Player 2 (Even: 2,4,6,8)");
    bgf::PlayerType p2_type = this->prompt_player_type("Player 2");

    auto p1 = std::make_shared<bgf::Player<int>>(p1_name, 1, p1_type);
    auto p2 = std::make_shared<bgf::Player<int>>(p2_name, 2, p2_type);
    return { p1, p2 };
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