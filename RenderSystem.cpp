#include "RenderSystem.h"

#include <algorithm>

Renderer::Renderer(int width, int height)
    : width_(width), displayWidth_(width * 2), height_(height), frame_(displayWidth_ * height) {}

Renderer::~Renderer() {
    if (buffers_[0] != INVALID_HANDLE_VALUE) {
        CloseHandle(buffers_[0]);
    }
    if (buffers_[1] != INVALID_HANDLE_VALUE) {
        CloseHandle(buffers_[1]);
    }
}

bool Renderer::Initialize(std::string& err) {
    buffers_[0] = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr);
    buffers_[1] = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr);

    if (buffers_[0] == INVALID_HANDLE_VALUE || buffers_[1] == INVALID_HANDLE_VALUE) {
        err = "Failed to create console screen buffers.";
        return false;
    }

    ConfigureConsole(buffers_[0]);
    ConfigureConsole(buffers_[1]);
    SetConsoleActiveScreenBuffer(buffers_[backIndex_]);
    return true;
}

void Renderer::ConfigureConsole(HANDLE out) const {
    CONSOLE_CURSOR_INFO cursorInfo{};
    cursorInfo.bVisible = FALSE;
    cursorInfo.dwSize = 1;
    SetConsoleCursorInfo(out, &cursorInfo);

    // Use square-ish font cells so vertical and horizontal motion look consistent.
    CONSOLE_FONT_INFOEX fontInfo{};
    fontInfo.cbSize = sizeof(fontInfo);
    fontInfo.dwFontSize.X = 16;
    fontInfo.dwFontSize.Y = 16;
    fontInfo.FontFamily = FF_DONTCARE;
    fontInfo.FontWeight = FW_NORMAL;
    lstrcpyW(fontInfo.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(out, FALSE, &fontInfo);

    COORD size = {static_cast<short>(displayWidth_), static_cast<short>(height_)};
    SetConsoleScreenBufferSize(out, size);

    SMALL_RECT windowRect = {0, 0, static_cast<short>(displayWidth_ - 1), static_cast<short>(height_ - 1)};
    SetConsoleWindowInfo(out, TRUE, &windowRect);
}

void Renderer::PutCharRaw(int x, int y, char c, WORD attr) {
    if (x < 0 || x >= displayWidth_ || y < 0 || y >= height_) {
        return;
    }
    CHAR_INFO& cell = frame_[y * displayWidth_ + x];
    cell.Char.AsciiChar = c;
    cell.Attributes = attr;
}

void Renderer::PutChar(int x, int y, char c, WORD attr) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        return;
    }

    const int sx = x * 2;
    PutCharRaw(sx, y, c, attr);
    PutCharRaw(sx + 1, y, ' ', attr);
}

void Renderer::DrawText(int x, int y, const std::string& text, WORD attr) {
    if (y < 0 || y >= height_) {
        return;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        PutCharRaw(x + static_cast<int>(i), y, text[i], attr);
    }
}

void Renderer::DrawCenteredText(int y, const std::string& text, WORD attr) {
    const int x = (displayWidth_ - static_cast<int>(text.size())) / 2;
    DrawText(x, y, text, attr);
}

void Renderer::Present(HANDLE out) {
    SMALL_RECT writeRegion = {0, 0, static_cast<short>(displayWidth_ - 1), static_cast<short>(height_ - 1)};
    WriteConsoleOutputA(out, frame_.data(), COORD{static_cast<short>(displayWidth_), static_cast<short>(height_)}, COORD{0, 0}, &writeRegion);
}

void Renderer::Draw(const Snake& snake,
                    const Food& food,
                    int score,
                    const std::string& speedLabel,
                    bool showStart,
                    bool showPaused,
                    bool showEnded,
                    const std::string& notice) {
    for (CHAR_INFO& cell : frame_) {
        cell.Char.AsciiChar = ' ';
        cell.Attributes = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    }

    for (int x = 0; x < width_; ++x) {
        PutChar(x, 0, '#');
        PutChar(x, height_ - 1, '#');
    }
    for (int y = 0; y < height_; ++y) {
        PutChar(0, y, '#');
        PutChar(width_ - 1, y, '#');
    }

    const Position foodPos = food.GetPosition();
    PutChar(foodPos.x, foodPos.y, '*', FOREGROUND_RED | FOREGROUND_GREEN);

    const std::deque<Position>& body = snake.Body();
    if (!body.empty()) {
        PutChar(body.front().x, body.front().y, '@', FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        for (size_t i = 1; i < body.size(); ++i) {
            PutChar(body[i].x, body[i].y, 'o', FOREGROUND_GREEN);
        }
    }

    DrawText(1, height_ - 1,
             "Score:" + std::to_string(score) + " Speed:" + speedLabel +
                 " P:Pause K:Save L:Load Q:Quit");

    if (showStart) {
        DrawCenteredText(height_ / 2 - 2, "SNAKE", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        DrawCenteredText(height_ / 2, "N: New Game");
        DrawCenteredText(height_ / 2 + 1, "L: Load Save");
        DrawCenteredText(height_ / 2 + 2, "Q or ESC: Quit");
    }

    if (showPaused) {
        DrawCenteredText(height_ / 2 - 1, "PAUSED", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        DrawCenteredText(height_ / 2, "P: Resume  K: Save  L: Load");
    }

    if (showEnded) {
        DrawCenteredText(height_ / 2 - 1, "GAME OVER", FOREGROUND_RED | FOREGROUND_INTENSITY);
        DrawCenteredText(height_ / 2, "N: New Game  L: Load Save");
    }

    if (!notice.empty()) {
        DrawCenteredText(1, notice, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    }

    Present(buffers_[backIndex_]);
    SetConsoleActiveScreenBuffer(buffers_[backIndex_]);
    backIndex_ = 1 - backIndex_;
}