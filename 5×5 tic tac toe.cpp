#include "FiveByFive_Game.h"
#include <limits>

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

int FiveByFiveBoard::count_three_in_a_row(char sym) const
{
    int total = 0;

    for (int i = 0; i < 5; ++i)
    {
        for (int j = 0; j <= 2; ++j)
        {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym)
            {
                ++total;
            }
            if (board[j][i] == sym && board[j + 1][i] == sym && board[j + 2][i] == sym)
            {
                ++total;
            }
        }
    }

    for (int i = 0; i <= 2; ++i)
    {
        for (int j = 0; j <= 2; ++j)
        {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym)
            {
                ++total;
            }
            if (board[i][j + 2] == sym && board[i + 1][j + 1] == sym && board[i + 2][j] == sym)
            {
                ++total;
            }
        }
    }

    return total;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char> &move)
{
    if (n_moves >= 24)
    {
        return false;
    }

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }
    if (sym != 'X' && sym != 'O')
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
    {
        return false;
    }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_a_row(me) > count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
    {
        return false;
    }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_a_row(me) < count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
    {
        return false;
    }

    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_a_row(me) == count_three_in_a_row(opp);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24)
    {
        return moves;
    }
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

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players()
{
    std::string p1_name = this->prompt_player_name("Player 1 (X)");
    bgf::PlayerType p1_type = this->prompt_player_type("Player 1");

    std::string p2_name = this->prompt_player_name("Player 2 (O)");
    bgf::PlayerType p2_type = this->prompt_player_type("Player 2");

    std::shared_ptr<bgf::Player<char>> p1 = (p1_type == bgf::PlayerType::HUMAN)
                                                ? std::make_shared<bgf::Player<char>>(p1_name, 'X', p1_type)
                                                : std::make_shared<bgf::RandomPlayer<char>>(p1_name, 'X');

    std::shared_ptr<bgf::Player<char>> p2 = (p2_type == bgf::PlayerType::HUMAN)
                                                ? std::make_shared<bgf::Player<char>>(p2_name, 'O', p2_type)
                                                : std::make_shared<bgf::RandomPlayer<char>>(p2_name, 'O');

    return {p1, p2};
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") -> enter row (0-4) and col (0-4): ";
    if (!(std::cin >> x >> y))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
