#include "Snake.h"

void Snake::Reset(int startX, int startY, int length, Direction initialDir) {
    body_.clear();
    dir_ = initialDir;
    for (int i = 0; i < length; ++i) {
        body_.push_back(Position{startX - i, startY});
    }
}

Position Snake::NextHead() const {
    Position head = body_.front();
    switch (dir_) {
        case Direction::Up:
            --head.y;
            break;
        case Direction::Down:
            ++head.y;
            break;
        case Direction::Left:
            --head.x;
            break;
        case Direction::Right:
            ++head.x;
            break;
    }
    return head;
}

void Snake::Move(bool grow) {
    body_.push_front(NextHead());
    if (!grow) {
        body_.pop_back();
    }
}

bool Snake::Contains(const Position& pos) const {
    for (const Position& p : body_) {
        if (p == pos) {
            return true;
        }
    }
    return false;
}

const std::deque<Position>& Snake::Body() const {
    return body_;
}

void Snake::SetBody(const std::deque<Position>& body) {
    body_ = body;
}

Direction Snake::GetDirection() const {
    return dir_;
}

void Snake::SetDirection(Direction dir) {
    dir_ = dir;
}