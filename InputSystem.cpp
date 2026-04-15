#include "InputSystem.h"

#include <windows.h>

namespace {
bool IsOpposite(Direction a, Direction b) {
    return (a == Direction::Up && b == Direction::Down) ||
           (a == Direction::Down && b == Direction::Up) ||
           (a == Direction::Left && b == Direction::Right) ||
           (a == Direction::Right && b == Direction::Left);
}
}

bool Input::IsPressedOnce(int key) {
    return (GetAsyncKeyState(key) & 0x0001) != 0;
}

bool Input::IsHeld(int key) {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

bool Input::QuitRequested() {
    return IsPressedOnce(VK_ESCAPE) || IsPressedOnce('Q');
}

bool Input::NewGameRequested() {
    return IsPressedOnce('N');
}

bool Input::PauseToggleRequested() {
    return IsPressedOnce('P');
}

bool Input::SaveRequested() {
    return IsPressedOnce('K');
}

bool Input::LoadRequested() {
    return IsPressedOnce('L');
}

Direction Input::ReadDirection(Direction current) {
    Direction next = current;
    if (IsHeld(VK_UP) || IsHeld('W')) {
        next = Direction::Up;
    } else if (IsHeld(VK_DOWN) || IsHeld('S')) {
        next = Direction::Down;
    } else if (IsHeld(VK_LEFT) || IsHeld('A')) {
        next = Direction::Left;
    } else if (IsHeld(VK_RIGHT) || IsHeld('D')) {
        next = Direction::Right;
    }

    if (IsOpposite(current, next)) {
        return current;
    }
    return next;
}