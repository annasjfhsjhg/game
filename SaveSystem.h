#pragma once

#include <deque>
#include <string>

#include "Snake.h"

struct SaveData {
    std::deque<Position> snakeBody;
    Direction direction = Direction::Right;
    Position food{};
    int score = 0;
};

class SaveSystem {
public:
    explicit SaveSystem(std::string filePath = "savegame.txt");

    bool Save(const SaveData& data, std::string& err) const;
    bool Load(SaveData& data, std::string& err) const;

private:
    std::string filePath_;
};