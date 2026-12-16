#include "BoardGame_Framework.h"
#include "FiveByFive_Game.h"
#include "WordTTT_Game.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"
#include "XO_Game.h"
#include <array>
#include <cctype>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include "SUS_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "ConnectFour_Game.h"
#include "Infinity_Game.h"

class FiveFiveConsoleUI : public bgf::ConsoleUI<char>{
public:
    FiveFiveConsoleUI() : bgf::ConsoleUI<char>(){}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override{
        std::string name1;
        std::string name2;
        char sym1 = 'X';
        char sym2 = 'O';

        std::cout << "enter player 1 (" << sym1 << ") name: ";
        std::cin >> name1;
        std::cout << "enter player 2 (" << sym2 << ") name: ";
        std::cin >> name2;

        return {
            std::make_shared<bgf::Player<char>>(name1, sym1, bgf::PlayerType::HUMAN),
            std::make_shared<bgf::Player<char>>(name2, sym2, bgf::PlayerType::HUMAN)
        };
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override{
        int x = -1;
        int y = -1;

        std::cout << player.get_name() << " (" << player.get_symbol() << "), row (0-4): ";
        if(!(std::cin >> x)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "coordinates must be from 0 to 4\n";
            return std::nullopt;
        }

        std::cout << "col (0-4): ";
        if(!(std::cin >> y)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "coordinates must be from 0 to 4\n";
            return std::nullopt;
        }

        if(x < 0 || x >= 5 || y < 0 || y >= 5){
            std::cout << "coordinates must be from 0 to 4\n";
            return std::nullopt;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
};


class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI() : bgf::ConsoleUI<char>() {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override {
        std::string name1, name2;

        char sym1 = 'S';
        char sym2 = 'U';

        std::cout << "enter player 1 (S) name: ";
        std::cin >> name1;

        std::cout << "enter player 2 (U) name: ";
        std::cin >> name2;

        return {
            std::make_shared<bgf::Player<char>>(
                name1, sym1, bgf::PlayerType::HUMAN),

            std::make_shared<bgf::Player<char>>(
                name2, sym2, bgf::PlayerType::HUMAN)
        };
    }

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override {
        int x, y;

        std::cout << player.get_name()
                  << " (" << player.get_symbol()
                  << "), row (0-2): ";

        if (!(std::cin >> x)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "please enter a number\n";
            return std::nullopt;
        }

        std::cout << "col (0-2): ";

        if (!(std::cin >> y)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "please enter a number\n";
            return std::nullopt;
        }

        if (x < 0 || x >= 3 || y < 0 || y >= 3) {
            std::cout << "coordinates must be from 0 to 2\n";
            return std::nullopt;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
};
class ConnectFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    ConnectFourConsoleUI() : bgf::ConsoleUI<char>() {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override {
        std::string name1, name2;

        char sym1 = 'X';
        char sym2 = 'O';

        std::cout << "enter player 1 (X) name: ";
        std::cin >> name1;

        std::cout << "enter player 2 (O) name: ";
        std::cin >> name2;

        return {
            std::make_shared<bgf::Player<char>>(
                name1, sym1, bgf::PlayerType::HUMAN),

            std::make_shared<bgf::Player<char>>(
                name2, sym2, bgf::PlayerType::HUMAN)
        };
    }

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override {
        int col;

        std::cout << player.get_name()
                  << " (" << player.get_symbol()
                  << "), choose column (0-6): ";

        if (!(std::cin >> col)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "please enter a number\n";
            return std::nullopt;
        }

        if (col < 0 || col >= 7) {
            std::cout << "column must be from 0 to 6\n";
            return std::nullopt;
        }

        return bgf::Move<char>(0, col, player.get_symbol());
    }
};

void play_xo(){
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical(){
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_memory(){
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five(){
    auto ui = std::make_shared<FiveFiveConsoleUI>();
    auto board = std::make_shared<bgf::FiveByFiveBoard>('.');
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_sus(){
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<bgf::SUSBoard>('.');
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere(){
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond(){
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four(){
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid(){
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_connect_four() {
    auto ui = std::make_shared<ConnectFourConsoleUI>();
    auto board = std::make_shared<bgf::ConnectFourBoard>('.');
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

class WordTTTConsoleUI : public bgf::ConsoleUI<char>{
public:
    WordTTTConsoleUI() : bgf::ConsoleUI<char>(){}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override{
        std::string name1, name2;
        std::cout << "enter player 1 name: ";
        std::cin >> name1;
        std::cout << "enter player 2 name: ";
        std::cin >> name2;
        return {
            std::make_shared<bgf::Player<char>>(name1, 'A', bgf::PlayerType::HUMAN),
            std::make_shared<bgf::Player<char>>(name2, 'B', bgf::PlayerType::HUMAN)
        };
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override{
        int x = -1, y = -1;
        std::string token;
        std::cout << player.get_name() << ", row (0-2): ";
        if(!(std::cin >> x)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "coordinates must be from 0 to 2\n";
            return std::nullopt;
        }
        std::cout << "col (0-2): ";
        if(!(std::cin >> y)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "coordinates must be from 0 to 2\n";
            return std::nullopt;
        }
        if(x < 0 || x >= 3 || y < 0 || y >= 3){
            std::cout << "coordinates must be from 0 to 2\n";
            return std::nullopt;
        }
        std::cout << "letter (A-Z): ";
        if(!(std::cin >> token) || token.size() != 1){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "please enter a single letter from A to Z\n";
            return std::nullopt;
        }
        unsigned char uc = static_cast<unsigned char>(token[0]);
        if(!std::isalpha(uc)){
            std::cout << "please enter a single letter from A to Z\n";
            return std::nullopt;
        }
        return bgf::Move<char>(x, y, static_cast<char>(std::toupper(uc)));
    }
};

void play_word_ttt(){
    auto ui = std::make_shared<WordTTTConsoleUI>();
    auto board = std::make_shared<bgf::WordTTTBoard>('.', "dic.txt");
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity(){
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main(){
    while(true){
        std::cout << "\n==============================\n"
                  << "       FCAI Board Games\n"
                  << "==============================\n"
                  << "1. classic X-O (3x3)\n"
                  << "2. numerical Tic-Tac-Toe\n"
                  << "3. memory Tic-Tac-Toe\n"
                  << "4. 5x5 Tic-Tac-Toe\n"
                  << "5. SUS\n"
                  << "6. Misere Tic-Tac-Toe (#5)\n"
                  << "7. Diamond Tic-Tac-Toe (#6)\n"
                  << "8. 4x4 Tic-Tac-Toe (#7)\n"
                  << "9. Pyramid Tic-Tac-Toe (#8)\n"
                  << "10. Connect Four\n"
                  << "11. Word Tic-Tac-Toe\n"
                  << "12. Infinity Tic-Tac-Toe\n"
                  << "0. exit\n"
                  << "Choose a game: ";

        int choice;
        if(!(std::cin >> choice)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "please enter a number from 0 to 12\n";
            continue;
        }

        switch(choice){
        case 0: return 0;
        case 1: play_xo(); break;
        case 2: play_numerical(); break;
        case 3: play_memory(); break;
        case 4: play_five_by_five(); break;
        case 5: play_sus(); break;
        case 6: play_misere(); break;
        case 7: play_diamond(); break;
        case 8: play_four_by_four(); break;
        case 9: play_pyramid(); break;
        case 10:play_connect_four();break;
        case 11: play_word_ttt(); break;
        case 12: play_infinity(); break;
        default: std::cout << "invalid choice try again\n"; break;
        }
    }
}



