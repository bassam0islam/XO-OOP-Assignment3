#include "Infinity_Game.h"
#include <iostream>
#include <limits>

namespace {
bgf::PlayerType ask_player_type(const std::string& label) {
    std::cout << "Choose " << label << " type (1 human, 2 random): ";
    int choice;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter 1 or 2: ";
    }
    return choice == 2 ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

std::shared_ptr<bgf::Player<char>> make_infinity_player(const std::string& label, char symbol) {
    std::cout << "Enter " << label << " name: ";
    std::string name;
    std::getline(std::cin >> std::ws, name);
    const auto type = ask_player_type(label);
    if (type == bgf::PlayerType::RANDOM)
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}
}

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, ' ') {}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();
    if (!in_bounds(row, column) || board[row][column] != ' ' ||
        (symbol != 'X' && symbol != 'O')) return false;

    board[row][column] = symbol;
    ++n_moves;
    last_symbol = symbol;
    history.push_back({row, column, symbol});
    last_move_won = has_three(symbol);

    if (!last_move_won && history.size() > 6) {
        const auto oldest = history.front();
        board[oldest.row][oldest.column] = ' ';
        history.erase(history.begin());
    }
    return true;
}

bool InfinityBoard::has_three(char symbol) const {
    for (int i = 0; i < 3; ++i)
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) return true;
    return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
           (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return last_move_won && player.get_symbol() == last_symbol;
}

bool InfinityBoard::is_draw(const bgf::Player<char>&) const { return false; }

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 3; ++column)
            if (board[row][column] == ' ') moves.emplace_back(row, column, symbol);
    return moves;
}

InfinityConsoleUI::InfinityConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    return {
        make_infinity_player("Player X", 'X'),
        make_infinity_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, column;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0-2): ";
    if (!(std::cin >> row >> column) || row < 0 || row > 2 || column < 0 || column > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(row, column, player.get_symbol());
}
