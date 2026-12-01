#pragma once

#include "core/field.h"

class Game;

class Game_object {
private:
    bool active_ = true;

protected:
    void remove() { active_ = false; }

public:
    virtual ~Game_object() = default;
    virtual void act(Game& game) = 0;
    virtual void draw(Field& field) const = 0;

    virtual bool blocks(int, int) const { return false; }
    bool active() const { return active_; }
};
