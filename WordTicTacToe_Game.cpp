#include "WordTicTacToe_Game.h"
#include <cctype>
#include <fstream>

WordTicTacToeBoard::WordTicTacToeBoard(const std::string& dict_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dict_file);
}

void WordTicTacToeBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    std::string word;
    while (file >> word) {
        std::string cleaned;
        for (char ch : word) {
            if (std::isalpha(static_cast<unsigned char>(ch))) {
                cleaned.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
            }
        }
        if (cleaned.size() == 3) {
            dictionary.insert(cleaned);
        }
    }
}

bool WordTicTacToeBoard::is_valid_word_line(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) {
        return false;
    }
    std::string w{ a, b, c };
    return dictionary.count(w) > 0;
}

bool WordTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (!std::isalpha(static_cast<unsigned char>(letter))) {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool WordTicTacToeBoard::is_win(const bgf::Player<char>&) const {
    for (int i = 0; i < 3; ++i) {
        if (is_valid_word_line(board[i][0], board[i][1], board[i][2])) return true;
        if (is_valid_word_line(board[0][i], board[1][i], board[2][i])) return true;
    }

    if (is_valid_word_line(board[0][0], board[1][1], board[2][2])) return true;
    if (is_valid_word_line(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool WordTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9) && !is_win(player);
}

WordTicTacToeConsoleUI::WordTicTacToeConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordTicTacToeConsoleUI::setup_players() {
    std::string p1_name = this->prompt_player_name("Player 1");
    bgf::PlayerType p1_type = this->prompt_player_type("Player 1");

    std::string p2_name = this->prompt_player_name("Player 2");
    bgf::PlayerType p2_type = this->prompt_player_type("Player 2");

    auto p1 = std::make_shared<bgf::Player<char>>(p1_name, 'A', p1_type);
    auto p2 = std::make_shared<bgf::Player<char>>(p2_name, 'A', p2_type);
    return { p1, p2 };
}

std::optional<bgf::Move<char>> WordTicTacToeConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char ch;
    std::cout << player.get_name() << " -> enter row (0-2), col (0-2), and letter (A-Z): ";
    if (!(std::cin >> x >> y >> ch)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, ch);
}
