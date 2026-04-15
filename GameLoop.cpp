#include "GameLoop.h"

#include <chrono>
#include <iostream>
#include <thread>

#include "InputSystem.h"

Game::Game()
    : renderer_(kWidth, kHeight), saveSystem_("savegame.txt") {
    std::random_device rd;
    rng_ = std::mt19937(rd());
}

int Game::Run() {
    std::string err;
    if (!renderer_.Initialize(err)) {
        std::cerr << err << std::endl;
        return 1;
    }

    while (phase_ != GamePhase::Quit) {
        const auto frameStart = std::chrono::steady_clock::now();
        const int frameMs = GetFrameMs();

        TickInput();
        TickUpdate();

        renderer_.Draw(
            snake_,
            food_,
            score_,
            GetSpeedLabel(),
            phase_ == GamePhase::Start,
            phase_ == GamePhase::Paused,
            phase_ == GamePhase::Ended,
            noticeFrames_ > 0 ? notice_ : "");

        if (noticeFrames_ > 0) {
            --noticeFrames_;
        }

        const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - frameStart);
        if (elapsed.count() < frameMs) {
            std::this_thread::sleep_for(std::chrono::milliseconds(frameMs - elapsed.count()));
        }
    }

    return 0;
}

void Game::InitNewGame() {
    snake_.Reset(kWidth / 2, kHeight / 2, kInitialSnakeLength, Direction::Right);
    food_.Spawn(kWidth, kHeight, snake_.Body(), rng_);
    score_ = 0;
    phase_ = GamePhase::Playing;
    notice_.clear();
    noticeFrames_ = 0;
}

void Game::TickInput() {
    if (Input::QuitRequested()) {
        phase_ = GamePhase::Quit;
        return;
    }

    if (phase_ == GamePhase::Start) {
        if (Input::NewGameRequested()) {
            InitNewGame();
        } else if (Input::LoadRequested()) {
            TryLoad();
        }
        return;
    }

    if (phase_ == GamePhase::Ended) {
        if (Input::NewGameRequested()) {
            InitNewGame();
        } else if (Input::LoadRequested()) {
            TryLoad();
        }
        return;
    }

    if (phase_ == GamePhase::Paused) {
        if (Input::PauseToggleRequested()) {
            phase_ = GamePhase::Playing;
        } else if (Input::SaveRequested()) {
            TrySave();
        } else if (Input::LoadRequested()) {
            TryLoad();
        }
        return;
    }

    if (phase_ != GamePhase::Playing) {
        return;
    }

    if (Input::PauseToggleRequested()) {
        phase_ = GamePhase::Paused;
        return;
    }

    if (Input::SaveRequested()) {
        TrySave();
    }

    snake_.SetDirection(Input::ReadDirection(snake_.GetDirection()));
}

void Game::TickUpdate() {
    if (phase_ != GamePhase::Playing) {
        return;
    }

    const Position nextHead = snake_.NextHead();
    if (!IsInBounds(nextHead) || snake_.Contains(nextHead)) {
        phase_ = GamePhase::Ended;
        SetNotice("Game Over: N new game, L load");
        return;
    }

    const bool grow = (nextHead == food_.GetPosition());
    snake_.Move(grow);

    if (grow) {
        score_ += 10;
        food_.Spawn(kWidth, kHeight, snake_.Body(), rng_);
    }
}

void Game::TrySave() {
    std::string err;
    if (saveSystem_.Save(BuildSaveData(), err)) {
        SetNotice("Saved");
    } else {
        SetNotice("Save failed: " + err);
    }
}

void Game::TryLoad() {
    SaveData data;
    std::string err;
    if (!saveSystem_.Load(data, err)) {
        SetNotice("Load failed: " + err);
        return;
    }

    for (const Position& p : data.snakeBody) {
        if (!IsInBounds(p)) {
            SetNotice("Load failed: snake out of bounds");
            return;
        }
    }
    if (!IsInBounds(data.food)) {
        SetNotice("Load failed: food out of bounds");
        return;
    }

    for (const Position& p : data.snakeBody) {
        if (p == data.food) {
            SetNotice("Load failed: invalid food position");
            return;
        }
    }

    snake_.SetBody(data.snakeBody);
    snake_.SetDirection(data.direction);

    score_ = data.score;
    food_.SetPosition(data.food);

    phase_ = GamePhase::Paused;
    SetNotice("Loaded. Press P to continue");
}

void Game::SetNotice(const std::string& text, int frames) {
    notice_ = text;
    noticeFrames_ = frames;
}

int Game::GetFrameMs() const {
    if (score_ >= 120) {
        return kMinFrameMs;
    }
    if (score_ >= 60) {
        return 80;
    }
    return kBaseFrameMs;
}

std::string Game::GetSpeedLabel() const {
    const int frameMs = GetFrameMs();
    if (frameMs <= 60) {
        return "High";
    }
    if (frameMs <= 80) {
        return "Medium";
    }
    return "Low";
}

bool Game::IsInBounds(const Position& p) const {
    return p.x > 0 && p.x < kWidth - 1 && p.y > 0 && p.y < kHeight - 1;
}

SaveData Game::BuildSaveData() const {
    SaveData data;
    data.snakeBody = snake_.Body();
    data.direction = snake_.GetDirection();
    data.food = food_.GetPosition();
    data.score = score_;
    return data;
}