#include "keeper.h"
#include "core/game.h"

void Keeper::act(Game& game) {
    int next_x = x_ + game.movement();
    if (next_x >= 1 && next_x <= Field::width - 2) {
        x_ = next_x;
    }
}

void Keeper::draw(Field& field) const {
    std::string& row = field.rows[Field::goal_line];
    row[x_ - 1] = '[';
    row[x_] = 'K';
    row[x_ + 1] = ']';
}

bool Keeper::blocks(int x, int y) const {
    if (y != Field::goal_line) {
        return false;
    }
    return x >= x_ - 1 && x <= x_ + 1;
}
