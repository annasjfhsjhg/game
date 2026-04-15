#pragma once

#include "Snake.h"

class Input {
public:
    static bool QuitRequested();
    static bool NewGameRequested();
    static bool PauseToggleRequested();
    static bool SaveRequested();
    static bool LoadRequested();

    static Direction ReadDirection(Direction current);

private:
    static bool IsPressedOnce(int key);
    static bool IsHeld(int key);
};