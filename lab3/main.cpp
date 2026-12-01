#include "core/game.h"
#include "terminal/scoreboard.h"
#include "terminal/terminal.h"

#include <chrono>
#include <exception>
#include <iostream>
#include <thread>

int main() {
    try {
        Game game;
        Terminal terminal;
        const std::chrono::milliseconds tick_duration(90);

        std::cout << match_frame(game) << std::flush;
        while (!game.finished()) {
            std::this_thread::sleep_for(tick_duration);
            Input input = terminal.read_input();
            if (input.quit) {
                break;
            }
            game.tick(input.movement);
            std::cout << match_frame(game) << std::flush;
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
