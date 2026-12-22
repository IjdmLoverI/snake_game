// Console snake for Windows: keyboard, timing and drawing live here.
// The rules are in snake.hpp.
#include <conio.h>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <chrono>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <thread>

#include "snake.hpp"

namespace {

constexpr int kWidth = 40;
constexpr int kHeight = 20;
constexpr std::chrono::milliseconds kTick{110};  // same speed on every computer

// A fixed position used for the picture in the README: `snake --frame`.
snake::Game demo_game() {
    snake::Game g(kWidth, kHeight, 1);
    // Head on the right, the tail runs left, then down, then right again.
    g.body.clear();
    const snake::Point path[] = {{22, 5}, {21, 5}, {20, 5}, {19, 5}, {18, 5}, {17, 5}, {16, 5},
                                 {15, 5}, {15, 6}, {15, 7}, {15, 8}, {15, 9}, {16, 9}, {17, 9}};
    for (const snake::Point& p : path) g.body.push_back(p);
    g.fruit = {28, 5};
    g.score = 110;
    return g;
}

void clear_screen(HANDLE out) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(out, &info)) return;
    const DWORD cells = static_cast<DWORD>(info.dwSize.X) * static_cast<DWORD>(info.dwSize.Y);
    DWORD written = 0;
    FillConsoleOutputCharacterA(out, ' ', cells, {0, 0}, &written);
    SetConsoleCursorPosition(out, {0, 0});
}

}  // namespace

int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "--frame") == 0) {
        std::cout << snake::render(demo_game());
        return 0;
    }

    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor{};
    GetConsoleCursorInfo(out, &cursor);
    CONSOLE_CURSOR_INFO hidden = cursor;
    hidden.bVisible = FALSE;
    SetConsoleCursorInfo(out, &hidden);
    clear_screen(out);

    const auto seed = static_cast<std::uint32_t>(
        std::chrono::steady_clock::now().time_since_epoch().count());
    snake::Game game(kWidth, kHeight, seed);

    auto next_tick = std::chrono::steady_clock::now() + kTick;
    bool quit = false;
    auto draw = [&] {
        SetConsoleCursorPosition(out, {0, 0});
        std::cout << snake::render(game) << "Move: WASD or arrows. Quit: Q." << std::flush;
    };
    draw();

    while (!game.over && !quit) {
        while (_kbhit()) {
            const int c = _getch();
            if (c == 0 || c == 0xE0) {  // arrow keys come as two codes
                switch (_getch()) {
                    case 72: game.turn(snake::Dir::Up); break;
                    case 80: game.turn(snake::Dir::Down); break;
                    case 75: game.turn(snake::Dir::Left); break;
                    case 77: game.turn(snake::Dir::Right); break;
                    default: break;
                }
            } else {
                switch (c) {
                    case 'w': case 'W': game.turn(snake::Dir::Up); break;
                    case 's': case 'S': game.turn(snake::Dir::Down); break;
                    case 'a': case 'A': game.turn(snake::Dir::Left); break;
                    case 'd': case 'D': game.turn(snake::Dir::Right); break;
                    case 'q': case 'Q': case 'x': case 'X': quit = true; break;
                    default: break;
                }
            }
        }
        if (std::chrono::steady_clock::now() >= next_tick) {
            game.step();
            draw();
            // Not `next_tick += kTick`: after a paused console that would play many steps at once.
            next_tick = std::chrono::steady_clock::now() + kTick;
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }

    SetConsoleCursorInfo(out, &cursor);
    std::cout << "\n";
    return 0;
}
