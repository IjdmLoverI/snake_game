# snake_game

The classic snake game in the Windows console. Eat the fruit, grow longer, do not hit a wall or yourself.

![The game, one frame](docs/screenshot.png)

## Play

| Key | Action |
| --- | --- |
| W A S D or arrow keys | turn |
| Q | quit |

You cannot turn straight back. Each fruit gives 10 points. Fill the whole field to win.

## Build

Needs Windows, CMake 3.16 or newer and a C++20 compiler (for example Visual Studio).

    cmake -B build
    cmake --build build --config Release

Run `build\Release\snake.exe`. The tests run with `ctest --test-dir build -C Release`.
A Windows build of every pull request is also made by GitHub Actions (see the Actions tab).

## How it works

The rules and the text picture are in `src/snake.cpp` and have no console calls, so they have tests.
`src/main.cpp` only reads keys and draws.
`snake --frame` prints one frame as text; that is how the screenshot above was made.

MIT licence, see `LICENSE`.

An early hobby project from 2023, tidied up in December 2026.
