#pragma once

#include <deque>

struct Position {
    int x = 0;
    int y = 0;

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

class Snake {
public:
    void Reset(int startX, int startY, int length, Direction initialDir = Direction::Right);
    Position NextHead() const;
    void Move(bool grow);
    bool Contains(const Position& pos) const;

    const std::deque<Position>& Body() const;
    void SetBody(const std::deque<Position>& body);
    Direction GetDirection() const;
    void SetDirection(Direction dir);

private:
    std::deque<Position> body_;
    Direction dir_ = Direction::Right;
};