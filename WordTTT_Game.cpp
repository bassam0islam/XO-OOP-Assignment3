#include "WordTTT_Game.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

namespace bgf {

void WordTTTBoard::load_dictionary(const std::string& path){
    std::ifstream file(path);
    if(!file.is_open()){
        file.open("../" + path);
    }
    if(!file.is_open()){
        std::cout << "warning: could not open " << path << "\n";
        return;
    }
    std::string word;
    while(file >> word){
        std::string clean;
        for(char ch : word){
            if(std::isalpha(static_cast<unsigned char>(ch))){
                clean.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
            }
        }
        if(clean.size() == 3){
            dictionary.insert(clean);
        }
    }
}

bool WordTTTBoard::has_valid_word() const{
    auto check_three = [&](char a, char b, char c) -> bool {
        if(a == '.' || b == '.' || c == '.'){
            return false;
        }
        std::string w;
        w.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(a))));
        w.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(b))));
        w.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
        if(dictionary.find(w) != dictionary.end()){
            return true;
        }
        std::reverse(w.begin(), w.end());
        return dictionary.find(w) != dictionary.end();
    };

    for(int i = 0; i < 3; i++){
        if(check_three(board[i][0], board[i][1], board[i][2])){
            return true;
        }
        if(check_three(board[0][i], board[1][i], board[2][i])){
            return true;
        }
    }

    if(check_three(board[0][0], board[1][1], board[2][2])){
        return true;
    }
    if(check_three(board[0][2], board[1][1], board[2][0])){
        return true;
    }

    return false;
}

WordTTTBoard::WordTTTBoard(char blank, const std::string& dict_path) : Board<char>(3, 3, blank){
    load_dictionary(dict_path);
}

bool WordTTTBoard::update_board(const Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if(n_moves >= 9){
        return false;
    }
    if(x < 0 || x >= rows || y < 0 || y >= columns){
        return false;
    }
    if(!std::isalpha(static_cast<unsigned char>(sym))){
        return false;
    }
    if(board[x][y] != '.'){
        return false;
    }

    board[x][y] = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
    n_moves += 1;
    return true;
}

bool WordTTTBoard::is_win(const Player<char>& player) const{
    (void)player;
    return has_valid_word();
}

bool WordTTTBoard::is_lose(const Player<char>& player) const{
    (void)player;
    return false;
}

bool WordTTTBoard::is_draw(const Player<char>& player) const{
    (void)player;
    if(has_valid_word()){
        return false;
    }
    return n_moves >= 9;
}

}
