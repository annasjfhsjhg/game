#pragma once

#include <string>
#include <vector>
#include <windows.h>

#include "Food.h"
#include "Snake.h"

class Renderer {
public:
    Renderer(int width, int height);
    ~Renderer();

    bool Initialize(std::string& err);
    void Draw(const Snake& snake,
              const Food& food,
              int score,
              const std::string& speedLabel,
              bool showStart,
              bool showPaused,
              bool showEnded,
              const std::string& notice);

private:
    void PutCharRaw(int x, int y, char c, WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    void ConfigureConsole(HANDLE out) const;
    void PutChar(int x, int y, char c, WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    void DrawText(int x, int y, const std::string& text, WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    void DrawCenteredText(int y, const std::string& text, WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    void Present(HANDLE out);

    int width_;
    int displayWidth_;
    int height_;
    HANDLE buffers_[2] = {INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE};
    int backIndex_ = 0;
    std::vector<CHAR_INFO> frame_;
};