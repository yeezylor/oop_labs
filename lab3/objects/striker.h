#pragma once

#include "game_object.h"

#include <random>

class Striker final : public Game_object {
private:
    static constexpr int move_interval = 3;
    static constexpr int shot_interval = 24;
    int x_ = Field::width / 2;
    int direction_ = 1;
    int ticks_ = 0;
    std::mt19937 random_;
    std::uniform_int_distribution<int> aim_{-1, 1};

    void move();

public:
    Striker();
    void act(Game& game) override;
    void draw(Field& field) const override;
};
