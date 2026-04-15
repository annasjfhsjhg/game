#include "Food.h"

void Food::Spawn(int width, int height, const std::deque<Position>& snakeBody, std::mt19937& rng) {
    std::uniform_int_distribution<int> xDist(1, width - 2);
    std::uniform_int_distribution<int> yDist(1, height - 2);

    while (true) {
        Position next{xDist(rng), yDist(rng)};
        bool onSnake = false;
        for (const Position& p : snakeBody) {
            if (p == next) {
                onSnake = true;
                break;
            }
        }
        if (!onSnake) {
            pos_ = next;
            return;
        }
    }
}

Position Food::GetPosition() const {
    return pos_;
}

void Food::SetPosition(const Position& pos) {
    pos_ = pos;
}