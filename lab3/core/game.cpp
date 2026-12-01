#include "game.h"
#include "objects/keeper.h"
#include "objects/striker.h"

#include <utility>

Game::Game() {
    objects_.push_back(std::make_unique<Keeper>());
    objects_.push_back(std::make_unique<Striker>());
}

void Game::tick(int movement) {
    if (finished()) {
        return;
    }
    movement_ = movement;
    // Мяч, добавленный во время удара, начнёт двигаться со следующего такта.
    const size_t object_count = objects_.size();
    for (size_t i = 0; i < object_count; i++) {
        objects_[i]->act(*this);
    }
    remove_inactive_objects();
}

void Game::remove_inactive_objects() {
    auto it = objects_.begin();
    while (it != objects_.end()) {
        if ((*it)->active()) {
            ++it;
        } else {
            it = objects_.erase(it);
        }
    }
}

void Game::spawn(std::unique_ptr<Game_object> object) {
    objects_.push_back(std::move(object));
}

bool Game::blocked(int x, int y) const {
    for (const auto& object : objects_) {
        if (object->active() && object->blocks(x, y)) {
            return true;
        }
    }
    return false;
}

void Game::finish_shot(int x, int y) {
    if (blocked(x, y)) {
        ++saves_;
        last_shot_ = Shot_result::save;
    } else {
        ++goals_;
        last_shot_ = Shot_result::goal;
    }
}

Field Game::field() const {
    Field field;
    for (const auto& object : objects_) {
        object->draw(field);
    }
    return field;
}

bool Game::won() const {
    return saves_ >= save_target;
}

bool Game::finished() const {
    return won() || goals_ >= goal_limit;
}
