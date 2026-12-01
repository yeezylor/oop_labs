#include "striker.h"
#include "ball.h"
#include "core/game.h"

#include <utility>

Striker::Striker() {
    std::random_device seed;
    random_.seed(seed());
}

void Striker::move() {
    if (x_ == 0 || x_ == Field::width - 1) {
        direction_ = -direction_;
    }
    x_ += direction_;
}

void Striker::act(Game& game) {
    ++ticks_;
    if (ticks_ % move_interval == 0) {
        move();
    }
    if (ticks_ == shot_interval) {
        int shot_direction = aim_(random_);
        auto ball = std::make_unique<Ball>(x_, shot_direction);
        game.spawn(std::move(ball));
        ticks_ = 0;
    }
}

void Striker::draw(Field& field) const {
    field.rows.front()[x_] = 'S';
}
