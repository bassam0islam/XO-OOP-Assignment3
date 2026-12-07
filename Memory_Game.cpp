#include "Memory_Game.h"
#include <iostream>
#include <limits>

namespace {
bgf::PlayerType prompt_group_player_type(const std::string& label) {
    std::cout << "choose " << label << " type:\n1. human\n2. random computer\n> ";
    int choice = 0;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "enter 1 or 2: ";
    }
    return choice == 2 ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

template <typename T>
std::shared_ptr<bgf::Player<T>> make_group_player(
    const std::string& label, T symbol, bgf::PlayerType type) {
    std::string name;
    std::cout << "enter " << label << " name: ";
    std::getline(std::cin >> std::ws, name);
    if (type == bgf::PlayerType::RANDOM)
        return std::make_shared<bgf::RandomPlayer<T>>(name, symbol);
    return std::make_shared<bgf::Player<T>>(name, symbol, bgf::PlayerType::HUMAN);
}

bool read_coordinate(const char* prompt, int& value) {
    std::cout << prompt;
    if (std::cin >> value && value >= 0 && value <= 2) return true;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "coordinates must be from 0 to 2\n";
    return false;
}
}

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    const int r = move.get_x(), c = move.get_y();
    const char symbol = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != ' ' || (symbol != 'X' && symbol != 'O')) return false;
    board[r][c] = symbol;
    ++n_moves;
    return true;
}

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    const int r = move.get_x(), c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] == ' ') return false;
    board[r][c] = ' ';
    --n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    const char s = player.get_symbol();
    for (int i = 0; i < 3; ++i)
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) return true;
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MemoryBoard::is_draw(const bgf::Player<char>&) const { return n_moves == 9; }

std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return std::make_unique<MemoryBoard>(*this);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == ' ') moves.emplace_back(r, c, symbol);
    return moves;
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    auto view = board;
    for (auto& row : view)
        for (char& cell : row)
            if (cell != ' ') cell = '?';
    return view;
}

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto t1 = prompt_group_player_type("player X");
    auto p1 = make_group_player<char>("player X", 'X', t1);
    auto t2 = prompt_group_player_type("player O");
    auto p2 = make_group_player<char>("player O", 'O', t2);
    return { p1, p2 };
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ") choose a cell\n";
    if (!read_coordinate("row (0-2): ", r) || !read_coordinate("column (0-2): ", c)) return std::nullopt;
    return bgf::Move<char>(r, c, player.get_symbol());
}
