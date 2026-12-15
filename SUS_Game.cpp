#include "SUS_Game.h"
#include <cctype>
#include <limits>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK) {}

int SUSBoard::count_sus_sequences() const
{
    int total = 0;

    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
        {
            ++total;
        }
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')
        {
            ++total;
        }
    }

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
    {
        ++total;
    }
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
    {
        ++total;
    }

    return total;
}

bool SUSBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }
    if (sym != 'S' && sym != 'U')
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 9)
    {
        return false;
    }
    int total = count_sus_sequences();
    bool p1_turn_last = (n_moves % 2 == 1);
    bool is_p1 = (player.get_symbol() == 'S');
    if (is_p1 == p1_turn_last)
    {
        return total > 0;
    }
    return false;
}

bool SUSBoard::is_lose(const bgf::Player<char> &player) const
{
    if (n_moves < 9)
    {
        return false;
    }
    return !is_win(player) && !is_draw(player);
}

bool SUSBoard::is_draw(const bgf::Player<char> &) const
{
    return (n_moves == 9) && (count_sus_sequences() == 0);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] == BLANK)
            {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players()
{
    std::string p1_name = this->prompt_player_name("Player 1 (S)");
    bgf::PlayerType p1_type = this->prompt_player_type("Player 1");

    std::string p2_name = this->prompt_player_name("Player 2 (U)");
    bgf::PlayerType p2_type = this->prompt_player_type("Player 2");

    std::shared_ptr<bgf::Player<char>> p1 = (p1_type == bgf::PlayerType::HUMAN)
                                                ? std::make_shared<bgf::Player<char>>(p1_name, 'S', p1_type)
                                                : std::make_shared<bgf::RandomPlayer<char>>(p1_name, 'S');

    std::shared_ptr<bgf::Player<char>> p2 = (p2_type == bgf::PlayerType::HUMAN)
                                                ? std::make_shared<bgf::Player<char>>(p2_name, 'U', p2_type)
                                                : std::make_shared<bgf::RandomPlayer<char>>(p2_name, 'U');

    return {p1, p2};
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") -> enter row (0-2) and col (0-2): ";
    if (!(std::cin >> x >> y))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}