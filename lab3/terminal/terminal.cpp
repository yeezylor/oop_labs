#include "terminal.h"

#include <conio.h>
#include <iostream>
#include <stdexcept>

Terminal::Terminal() : output_(GetStdHandle(STD_OUTPUT_HANDLE)),
    original_code_page_(GetConsoleOutputCP()) {
    if (!GetConsoleMode(output_, &original_mode_)) {
        throw std::runtime_error("Please open the game in a Windows terminal.");
    }
    if (!GetConsoleCursorInfo(output_, &original_cursor_)) {
        throw std::runtime_error("Cannot read the console cursor settings.");
    }
    DWORD color_mode = original_mode_ | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (!SetConsoleMode(output_, color_mode)) {
        throw std::runtime_error("Cannot enable terminal colors.");
    }
    if (!SetConsoleOutputCP(CP_UTF8)) {
        SetConsoleMode(output_, original_mode_);
        throw std::runtime_error("Cannot enable UTF-8 in the terminal.");
    }
    CONSOLE_CURSOR_INFO cursor = original_cursor_;
    cursor.bVisible = FALSE;
    SetConsoleCursorInfo(output_, &cursor);
    std::cout << "\x1b[2J";
}

Terminal::~Terminal() {
    std::cout.flush();
    SetConsoleCursorInfo(output_, &original_cursor_);
    SetConsoleOutputCP(original_code_page_);
    SetConsoleMode(output_, original_mode_);
}

Input Terminal::read_input() const {
    Input input;
    while (_kbhit()) {
        int key = _getch();
        // Для стрелок _getch() сначала возвращает префикс, затем код клавиши.
        if (key == 0 || key == 224) {
            int arrow = _getch();
            if (arrow == 75) {
                input.movement = -1;
            } else if (arrow == 77) {
                input.movement = 1;
            }
        } else if (key == 'a' || key == 'A') {
            input.movement = -1;
        } else if (key == 'd' || key == 'D') {
            input.movement = 1;
        } else if (key == 'q' || key == 'Q') {
            input.quit = true;
        }
    }
    return input;
}
