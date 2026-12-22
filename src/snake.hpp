// Game rules for the snake game. No console or keyboard calls here,
// so everything in this file can be tested.
#pragma once

#include <cstdint>
#include <deque>
#include <random>
#include <string>

namespace snake {

struct Point {
    int x = 0;
    int y = 0;
    bool operator==(const Point&) const = default;
};

enum class Dir { Left, Right, Up, Down };

Dir opposite(Dir d);

struct Game {
    int width;   // number of free cells across (walls are drawn outside)
    int height;  // number of free cells down
    std::deque<Point> body;  // body.front() is the head
    Dir dir = Dir::Right;      // direction of the last move
    Dir pending = Dir::Right;  // direction for the next move
    Point fruit{0, 0};
    int score = 0;
    bool over = false;
    bool won = false;  // the snake fills the whole field
    std::mt19937 rng;

    Game(int w, int h, std::uint32_t seed);

    // Ask for a new direction. Turning straight back is ignored.
    void turn(Dir d);
    // Move the snake one cell. Does nothing once the game is over.
    void step();
    // Put the fruit on a random free cell. Returns false if there is none.
    bool place_fruit();
};

// One full picture of the game as text: walls, snake, fruit, score.
// Every frame has the same number of lines and the same line width.
std::string render(const Game& g);

}  // namespace snake
