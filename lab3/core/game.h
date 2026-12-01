#pragma once

#include "objects/game_object.h"

#include <memory>
#include <vector>

enum class Shot_result { none, save, goal };

class Game {
private:
    std::vector<std::unique_ptr<Game_object>> objects_;
    int movement_ = 0;
    int saves_ = 0;
    int goals_ = 0;
    Shot_result last_shot_ = Shot_result::none;

    void remove_inactive_objects();
    bool blocked(int x, int y) const;

public:
    static constexpr int save_target = 10;
    static constexpr int goal_limit = 3;

    Game();
    void tick(int movement);
    Field field() const;
    bool finished() const;
    bool won() const;

    int movement() const { return movement_; }
    int saves() const { return saves_; }
    int goals() const { return goals_; }
    Shot_result last_shot() const { return last_shot_; }

    void spawn(std::unique_ptr<Game_object> object);
    void finish_shot(int x, int y);
};
