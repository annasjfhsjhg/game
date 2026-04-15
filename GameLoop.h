#pragma once

#include <random>
#include <string>

#include "Food.h"
#include "RenderSystem.h"
#include "SaveSystem.h"
#include "Snake.h"

enum class GamePhase {
    Start,
    Playing,
    Paused,
    Ended,
    Quit
};

class Game {
public:
    Game();
    int Run();

private:
    static constexpr int kWidth = 40;
    static constexpr int kHeight = 22;
    static constexpr int kInitialSnakeLength = 3;
    static constexpr int kBaseFrameMs = 120;
    static constexpr int kMinFrameMs = 60;

    void InitNewGame();
    void TickInput();
    void TickUpdate();
    void TrySave();
    void TryLoad();
    void SetNotice(const std::string& text, int frames = 25);
    int GetFrameMs() const;
    std::string GetSpeedLabel() const;

    bool IsInBounds(const Position& p) const;

    SaveData BuildSaveData() const;

    Snake snake_;
    Food food_;
    Renderer renderer_;
    SaveSystem saveSystem_;

    std::mt19937 rng_;

    GamePhase phase_ = GamePhase::Start;
    int score_ = 0;
    std::string notice_;
    int noticeFrames_ = 0;
};