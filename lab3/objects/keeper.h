#pragma once

#include "game_object.h"

class Keeper final : public Game_object {
private:
    int x_ = Field::width / 2;

public:
    void act(Game& game) override;
    void draw(Field& field) const override;
    bool blocks(int x, int y) const override;
};
