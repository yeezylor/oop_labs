#include "scoreboard.h"
#include "core/game.h"

#include <sstream>

namespace {
constexpr char reset[] = "\x1b[0m";
constexpr char gold[] = "\x1b[1;93m";
constexpr char white[] = "\x1b[1;97m";
constexpr char light_grass[] = "\x1b[48;2;30;96;70m";
constexpr char dark_grass[] = "\x1b[48;2;24;82;60m";
constexpr char cursor_home[] = "\x1b[H";
constexpr char clear_line_end[] = "\x1b[K";

const char* match_status(const Game& game) {
    if (game.won()) {
        return "Победа! Десять сейвов.";
    }
    if (game.finished()) {
        return "Матч окончен. Три пропущенных.";
    }
    if (game.last_shot() == Shot_result::save) {
        return "Сейв! Удар отражён.";
    }
    if (game.last_shot() == Shot_result::goal) {
        return "Гол! Мяч в сетке.";
    }
    return "Приготовься к первому удару.";
}

void draw_pitch(std::ostream& out, const Field& field) {
    std::string line(Field::width, '-');
    out << "  +" << line << "+\n";
    for (int y = 0; y < Field::height; ++y) {
        out << "  |";
        // Цвет газона меняется через каждые две строки.
        if (y % 4 < 2) {
            out << light_grass;
        } else {
            out << dark_grass;
        }
        out << white << field.rows[y] << reset << "|\n";
    }
    out << "  |" << std::string(Field::width, '#') << "|\n"
        << "  +" << line << "+\n";
}
}

std::string match_frame(const Game& game) {
    std::ostringstream out;
    out << cursor_home << gold << "  ВРАТАРЬ" << reset << "  /  Серия ударов\n\n";
    out << "  Сейвы " << game.saves() << '/' << Game::save_target;
    out << "    Голы " << game.goals() << '/' << Game::goal_limit << clear_line_end << '\n';
    draw_pitch(out, game.field());
    out << "  " << gold << match_status(game) << reset << clear_line_end << "\n\n";
    out << "  Движение: ← → или A/D    Выход: Q\n";
    return out.str();
}
