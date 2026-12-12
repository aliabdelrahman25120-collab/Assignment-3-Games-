#include "PyramidTTT.h"

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, blockedSymbol) {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (isValidPyramidCell(r, c)) {
                board[r][c] = blankSymbol;
            }
        }
    }
}

bool PyramidBoard::isValidPyramidCell(int x, int y) const {
    if (x == 0) return y == 2;
    if (x == 1) return y >= 1 && y <= 3;
    if (x == 2) return y >= 0 && y <= 4;
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || !isValidPyramidCell(x, y)) return false;
    if (board[x][y] != blankSymbol) return false;

    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || !isValidPyramidCell(x, y)) return false;
    if (board[x][y] != symbol) return false;

    board[x][y] = blankSymbol;
    n_moves--;
    return true;
}

bool PyramidBoard::hasThreeInARow(char symbol) const {
    if (board[0][2] == symbol && board[1][2] == symbol && board[2][2] == symbol) return true;
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) return true;
    if (board[0][2] == symbol && board[1][3] == symbol && board[2][4] == symbol) return true;

    if (board[1][1] == symbol && board[1][2] == symbol && board[1][3] == symbol) return true;

    for (int c = 0; c <= 2; ++c) {
        if (board[2][c] == symbol && board[2][c + 1] == symbol && board[2][c + 2] == symbol) {
            return true;
        }
    }

    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return hasThreeInARow(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> validMoves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (isValidPyramidCell(r, c) && board[r][c] == blankSymbol) {
                validMoves.emplace_back(r, c, symbol);
            }
        }
    }
    return validMoves;
}

PyramidUI::PyramidUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column: ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}