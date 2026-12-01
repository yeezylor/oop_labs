#pragma once

#include "game_object.h"

class Ball final : public Game_object {
private:
    static constexpr int move_interval = 2;
    int x_;
    int y_ = 1;
    int direction_;
    int ticks_ = 0;

public:
    Ball(int x, int direction);
    void act(Game& game) override;
    void draw(Field& field) const override;
};
