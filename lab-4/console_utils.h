// console_utils.h
// Simple console helpers: move the cursor, clear the screen, colors, etc.
// Works on Windows (WinAPI) and Linux/macOS (ANSI escape codes).
//
// Coordinates start at (0, 0) = top-left corner.
// x = column (goes right), y = row (goes down).
//
// Example:
//   #include "console_utils.h"
//   using namespace console;
//
//   int main() {
//       clearScreen();
//       gotoxy(10, 5);
//       std::cout << "Hello at column 10, row 5";
//       printAt(20, 8, "Printed at (20, 8)");
//       gotoxy(0, 12);
//   }

#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

#include <cstdio>
#include <iostream>
#include <string>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

namespace console {

enum Color {
  BLACK = 0,
  BLUE = 1,
  GREEN = 2,
  CYAN = 3,
  RED = 4,
  MAGENTA = 5,
  YELLOW = 6,
  WHITE = 7,
  GRAY = 8,
  LIGHT_BLUE = 9,
  LIGHT_GREEN = 10,
  LIGHT_CYAN = 11,
  LIGHT_RED = 12,
  LIGHT_MAGENTA = 13,
  LIGHT_YELLOW = 14,
  BRIGHT_WHITE = 15
};

// Move cursor (0-based coordinates)
inline void gotoxy(int x, int y) {
  std::cout << "\033[" << y + 1 << ";" << x + 1 << "H" << std::flush;
}

// Clear screen
inline void clearScreen() { std::cout << "\033[2J\033[H" << std::flush; }

// Print at position
inline void printAt(int x, int y, const std::string &text) {
  gotoxy(x, y);
  std::cout << text << std::flush;
}

// Hide cursor
inline void hideCursor() { std::cout << "\033[?25l" << std::flush; }

// Show cursor
inline void showCursor() { std::cout << "\033[?25h" << std::flush; }

// Set foreground and background colors
inline void setColor(int fg, int bg = BLACK) {
  auto toAnsi = [](int c) { return ((c & 1) << 2) | (c & 2) | ((c & 4) >> 2); };

  int fgCode = ((fg & 8) ? 90 : 30) + toAnsi(fg & 7);
  int bgCode = ((bg & 8) ? 100 : 40) + toAnsi(bg & 7);

  std::cout << "\033[" << fgCode << ";" << bgCode << "m" << std::flush;
}

// Reset colors
inline void resetColor() { std::cout << "\033[0m" << std::flush; }

// Read a line if terminal input is unavailable
inline int readLineKey() {
  std::string line;

  if (!std::getline(std::cin, line))
    return -1;

  return line.empty() ? '\n' : line[0];
}

// Read one key without pressing Enter
inline int getch() {
  std::cout << std::flush;

  termios oldSettings, newSettings;

  if (tcgetattr(STDIN_FILENO, &oldSettings) != 0)
    return readLineKey();

  newSettings = oldSettings;
  newSettings.c_lflag &= ~(ICANON | ECHO);

  if (tcsetattr(STDIN_FILENO, TCSANOW, &newSettings) != 0)
    return readLineKey();

  int ch = getchar();

  tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);

  return ch;
}

// Get terminal width
inline int getScreenWidth() {
  winsize w{};

  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_col > 0)
    return w.ws_col;

  return 80;
}

// Get terminal height
inline int getScreenHeight() {
  winsize w{};

  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_row > 0)
    return w.ws_row;

  return 24;
}

// Print centered text
inline void printCentered(int y, const std::string &text) {
  int x = (getScreenWidth() - static_cast<int>(text.length())) / 2;

  if (x < 0)
    x = 0;

  printAt(x, y, text);
}

// Sleep in milliseconds
inline void sleepMs(int ms) { usleep(ms * 1000); }

} // namespace console

#endif
