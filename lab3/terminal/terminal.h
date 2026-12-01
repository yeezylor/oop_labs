#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

struct Input {
    int movement = 0;
    bool quit = false;
};

class Terminal {
private:
    HANDLE output_;
    DWORD original_mode_;
    UINT original_code_page_;
    CONSOLE_CURSOR_INFO original_cursor_;

public:
    Terminal();
    ~Terminal();
    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;

    Input read_input() const;
};
