#include "DiamondTTT.h"

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, blockedSymbol) {
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (isValidDiamondCell(r, c)) {
                board[r][c] = blankSymbol;
            }
        }
    }
}

bool DiamondBoard::isValidDiamondCell(int x, int y) const {
    return std::abs(x - 3) + std::abs(y - 3) <= 3;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || !isValidDiamondCell(x, y)) return false;
    if (board[x][y] != blankSymbol) return false;

    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || !isValidDiamondCell(x, y)) return false;
    if (board[x][y] != symbol) return false;

    board[x][y] = blankSymbol;
    n_moves--;
    return true;
}

bool DiamondBoard::hasWinningLines(char symbol) const {
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    std::set<int> dirsOfThree;
    std::set<int> dirsOfFour;

    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (board[r][c] != symbol) continue;

            for (int d = 0; d < 4; ++d) {
                int len = 1;
                while (len < 4) {
                    int nr = r + dr[d] * len;
                    int nc = c + dc[d] * len;
                    if (in_bounds(nr, nc) && board[nr][nc] == symbol) {
                        len++;
                    }
                    else {
                        break;
                    }
                }

                if (len >= 3) dirsOfThree.insert(d);
                if (len >= 4) dirsOfFour.insert(d);
            }
        }
    }

    for (int d4 : dirsOfFour) {
        for (int d3 : dirsOfThree) {
            if (d4 != d3) return true;
        }
    }

    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return hasWinningLines(player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> validMoves;
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (isValidDiamondCell(r, c) && board[r][c] == blankSymbol) {
                validMoves.emplace_back(r, c, symbol);
            }
        }
    }
    return validMoves;
}

DiamondUI::DiamondUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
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

std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player) {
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