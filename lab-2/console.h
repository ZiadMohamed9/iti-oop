#ifndef CONSOLE_H
#define CONSOLE_H

// Linux / macOS replacement for the Windows <windows.h> console helpers.
// Uses ANSI escape codes, which Fedora's terminal understands.

#include <iostream>
#include <thread>
#include <chrono>

// Move the cursor to column x, row y (0-based, top-left of the screen is 0,0)
inline void gotoxy(int x, int y)
{
    std::cout << "\033[" << (y + 1) << ';' << (x + 1) << 'H' << std::flush;
}

// Clear the screen and put the cursor at the top-left
inline void clrscr()
{
    std::cout << "\033[2J\033[H" << std::flush;
}

namespace console_detail
{
    // Windows color bits are Blue=1, Green=2, Red=4; ANSI uses Red=1, Green=2, Blue=4.
    // So swap bit 0 and bit 2.
    inline int ansi(int c) { return ((c & 1) << 2) | (c & 2) | ((c & 4) >> 2); }

    // Colors 0-7 are normal, 8-15 are the bright versions (same as Windows)
    inline int fg(int c) { c &= 15; return ((c & 8) ? 90 : 30) + ansi(c & 7); }
    inline int bg(int c) { c &= 15; return ((c & 8) ? 100 : 40) + ansi(c & 7); }
}

// Sets text color (low 4 bits) AND background color (high 4 bits).
// Example: textattr(0x1F) = bright white text on blue background.
inline void textattr(int attr)
{
    std::cout << "\033[" << console_detail::fg(attr) << ';'
              << console_detail::bg(attr >> 4) << 'm' << std::flush;
}

// Sets only the text color (0-15) and keeps the current background.
inline void SetColor(int color)
{
    std::cout << "\033[" << console_detail::fg(color) << 'm' << std::flush;
}

// Back to the terminal's default colors
inline void resetcolor()
{
    std::cout << "\033[0m" << std::flush;
}

// Pause for ms milliseconds (same name as the Windows Sleep)
inline void Sleep(unsigned ms)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

#endif
