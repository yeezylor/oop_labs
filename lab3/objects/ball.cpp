#include "ball.h"
#include "core/game.h"

Ball::Ball(int x, int direction) : x_(x), direction_(direction) {}

void Ball::act(Game& game) {
    ++ticks_;
    if (ticks_ < move_interval) {
        return;
    }
    ticks_ = 0;
    int next_x = x_ + direction_;
    if (next_x < 0 || next_x >= Field::width) {
        direction_ = -direction_;
    }
    x_ += direction_;
    ++y_;
    if (y_ == Field::goal_line) {
        game.finish_shot(x_, y_);
        remove();
    }
}

void Ball::draw(Field& field) const {
    field.rows[y_][x_] = 'o';
}
