#include "SaveSystem.h"

#include <fstream>
#include <utility>

SaveSystem::SaveSystem(std::string filePath) : filePath_(std::move(filePath)) {}

bool SaveSystem::Save(const SaveData& data, std::string& err) const {
    if (data.snakeBody.empty()) {
        err = "No game to save";
        return false;
    }

    std::ofstream out(filePath_, std::ios::trunc);
    if (!out) {
        err = "Open save file failed";
        return false;
    }

    out << "SNAKE_SAVE_V1\n";
    out << data.score << "\n";
    out << static_cast<int>(data.direction) << "\n";
    out << data.food.x << ' ' << data.food.y << "\n";
    out << data.snakeBody.size() << "\n";
    for (const Position& p : data.snakeBody) {
        out << p.x << ' ' << p.y << "\n";
    }

    if (!out.good()) {
        err = "Write save failed";
        return false;
    }
    return true;
}

bool SaveSystem::Load(SaveData& data, std::string& err) const {
    std::ifstream in(filePath_);
    if (!in) {
        err = "Save file not found";
        return false;
    }

    std::string magic;
    std::getline(in, magic);
    if (magic != "SNAKE_SAVE_V1") {
        err = "Invalid save format";
        return false;
    }

    int score = 0;
    int dir = 0;
    int foodX = 0;
    int foodY = 0;
    size_t len = 0;

    if (!(in >> score >> dir >> foodX >> foodY >> len)) {
        err = "Corrupted save data";
        return false;
    }

    if (dir < static_cast<int>(Direction::Up) || dir > static_cast<int>(Direction::Right) || len == 0) {
        err = "Invalid save values";
        return false;
    }

    std::deque<Position> body;
    for (size_t i = 0; i < len; ++i) {
        int x = 0;
        int y = 0;
        if (!(in >> x >> y)) {
            err = "Corrupted snake positions";
            return false;
        }
        body.push_back(Position{x, y});
    }

    data.score = score;
    data.direction = static_cast<Direction>(dir);
    data.food = Position{foodX, foodY};
    data.snakeBody = std::move(body);
    return true;
}