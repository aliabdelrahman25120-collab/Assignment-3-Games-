#include "FourByFourTTT.h"

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, blankSymbol) {
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int fromX = *move.get_from_x();
    int fromY = *move.get_from_y();
    int toX = move.get_x();
    int toY = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(fromX, fromY) || !in_bounds(toX, toY)) return false;
    if (board[fromX][fromY] != symbol) return false;
    if (board[toX][toY] != blankSymbol) return false;

    int dist = std::abs(fromX - toX) + std::abs(fromY - toY);
    if (dist != 1) return false;

    board[fromX][fromY] = blankSymbol;
    board[toX][toY] = symbol;
    n_moves++;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int fromX = *move.get_from_x();
    int fromY = *move.get_from_y();
    int toX = move.get_x();
    int toY = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(fromX, fromY) || !in_bounds(toX, toY)) return false;
    if (board[toX][toY] != symbol || board[fromX][fromY] != blankSymbol) return false;

    board[toX][toY] = blankSymbol;
    board[fromX][fromY] = symbol;
    n_moves--;
    return true;
}

bool FourByFourBoard::hasThreeInARow(char symbol) const {
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == symbol && board[r][c + 1] == symbol && board[r][c + 2] == symbol)
                return true;
        }
    }

    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r <= 1; ++r) {
            if (board[r][c] == symbol && board[r + 1][c] == symbol && board[r + 2][c] == symbol)
                return true;
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == symbol && board[r + 1][c + 1] == symbol && board[r + 2][c + 2] == symbol)
                return true;
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 2; c < 4; ++c) {
            if (board[r][c] == symbol && board[r + 1][c - 1] == symbol && board[r + 2][c - 2] == symbol)
                return true;
        }
    }

    return false;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return hasThreeInARow(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return get_valid_moves('X').empty() && get_valid_moves('O').empty();
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> validMoves;
    const int dx[4] = { -1, 1, 0, 0 };
    const int dy[4] = { 0, 0, -1, 1 };

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == symbol) {
                for (int dir = 0; dir < 4; ++dir) {
                    int nr = r + dx[dir];
                    int nc = c + dy[dir];
                    if (in_bounds(nr, nc) && board[nr][nc] == blankSymbol) {
                        validMoves.emplace_back(nr, nc, symbol, r, c);
                    }
                }
            }
        }
    }
    return validMoves;
}

FourByFourUI::FourByFourUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players() {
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

std::optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player) {
    int fromX, fromY, toX, toY;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter source (row col) and destination (row col): ";

    if (!(std::cin >> fromX >> fromY >> toX >> toY)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(toX, toY, player.get_symbol(), fromX, fromY);
}