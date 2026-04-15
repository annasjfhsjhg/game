#pragma once

#include <deque>
#include <random>

#include "Snake.h"

class Food {
public:
    void Spawn(int width, int height, const std::deque<Position>& snakeBody, std::mt19937& rng);
    Position GetPosition() const;
    void SetPosition(const Position& pos);

private:
    Position pos_{};
};