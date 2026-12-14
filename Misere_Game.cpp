#include "Misere_Game.h"
#include <iostream>
#include <limits>

namespace {
bgf::PlayerType ask_type(const std::string& name) {
    std::cout << "Choose " << name << " type (1 human, 2 random): ";
    int value;
    while (!(std::cin >> value) || value < 1 || value > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter 1 or 2: ";
    }
    return value == 2 ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

std::shared_ptr<bgf::Player<char>> make_player(const std::string& label, char symbol) {
    std::cout << "Enter " << label << " name: ";
    std::string name;
    std::getline(std::cin >> std::ws, name);
    const auto type = ask_type(label);
    if (type == bgf::PlayerType::RANDOM)
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    return std::make_shared<bgf::Player<char>>(name, symbol, type);
}
}

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    const int r = move.get_x(), c = move.get_y();
    const char symbol = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != ' ' || (symbol != 'X' && symbol != 'O')) return false;
    board[r][c] = symbol;
    ++n_moves;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>&) const { return false; }

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    const char s = player.get_symbol();
    for (int i = 0; i < 3; ++i)
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) return true;
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MisereBoard::is_draw(const bgf::Player<char>&) const { return n_moves == 9; }

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == ' ') moves.emplace_back(r, c, symbol);
    return moves;
}

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    return {make_player("Player X", 'X'), make_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0-2): ";
    if (!(std::cin >> r >> c) || r < 0 || r > 2 || c < 0 || c > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
