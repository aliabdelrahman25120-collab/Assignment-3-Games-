#include "FourInARow_Game.h"
#include <limits>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, BLANK) {}

bool FourInARowBoard::check_four(char sym) const
{
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c <= columns - 4; ++c)
        {
            if (board[r][c] == sym && board[r][c + 1] == sym &&
                board[r][c + 2] == sym && board[r][c + 3] == sym)
            {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] == sym && board[r + 1][c] == sym &&
                board[r + 2][c] == sym && board[r + 3][c] == sym)
            {
                return true;
            }
        }
    }

    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 0; c <= columns - 4; ++c)
        {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym)
            {
                return true;
            }
        }
    }

    for (int r = 3; r < rows; ++r)
    {
        for (int c = 0; c <= columns - 4; ++c)
        {
            if (board[r][c] == sym && board[r - 1][c + 1] == sym &&
                board[r - 2][c + 2] == sym && board[r - 3][c + 3] == sym)
            {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::update_board(const bgf::Move<char> &move)
{
    int col = move.get_y();
    char sym = move.get_symbol();

    if (col < 0 || col >= columns)
    {
        return false;
    }
    if (sym != 'X' && sym != 'O')
    {
        return false;
    }

    for (int r = rows - 1; r >= 0; --r)
    {
        if (board[r][col] == BLANK)
        {
            board[r][col] = sym;
            ++n_moves;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char> &player) const
{
    return check_four(player.get_symbol());
}

bool FourInARowBoard::is_lose(const bgf::Player<char> &player) const
{
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    return check_four(opp);
}

bool FourInARowBoard::is_draw(const bgf::Player<char> &player) const
{
    return (n_moves == rows * columns) && !is_win(player) && !is_lose(player);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; ++c)
    {
        if (board[0][c] == BLANK)
        {
            moves.emplace_back(0, c, symbol);
        }
    }
    return moves;
}

FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players()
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

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int col;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") -> enter column (0-6): ";
    if (!(std::cin >> col))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}