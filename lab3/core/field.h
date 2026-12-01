#pragma once

#include <array>
#include <string>

struct Field {
    static constexpr int width = 25;
    static constexpr int height = 10;
    static constexpr int goal_line = height - 1;

    std::array<std::string, height> rows;

    Field() {
        rows.fill(std::string(width, ' '));
        rows[goal_line] = std::string(width, '-');
    }
};
