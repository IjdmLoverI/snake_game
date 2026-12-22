#include "snake.hpp"

#include <vector>

namespace snake {

Dir opposite(Dir d) {
    switch (d) {
        case Dir::Left: return Dir::Right;
        case Dir::Right: return Dir::Left;
        case Dir::Up: return Dir::Down;
        case Dir::Down: return Dir::Up;
    }
    return d;
}

Game::Game(int w, int h, std::uint32_t seed) : width(w), height(h), rng(seed) {
    // A snake of three cells in the middle, heading right.
    const int cy = h / 2;
    const int cx = w / 2;
    body = {{cx, cy}, {cx - 1, cy}, {cx - 2, cy}};
    place_fruit();
}

void Game::turn(Dir d) {
    if (d != opposite(dir)) pending = d;
}

bool Game::place_fruit() {
    std::vector<Point> free_cells;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            bool used = false;
            for (const Point& p : body) {
                if (p.x == x && p.y == y) {
                    used = true;
                    break;
                }
            }
            if (!used) free_cells.push_back({x, y});
        }
    }
    if (free_cells.empty()) return false;
    fruit = free_cells[rng() % free_cells.size()];
    return true;
}

void Game::step() {
    if (over) return;
    dir = pending;
    Point head = body.front();
    switch (dir) {
        case Dir::Left: --head.x; break;
        case Dir::Right: ++head.x; break;
        case Dir::Up: --head.y; break;
        case Dir::Down: ++head.y; break;
    }
    if (head.x < 0 || head.x >= width || head.y < 0 || head.y >= height) {
        over = true;
        return;
    }
    const bool grow = (head == fruit);
    // The tail cell is free again after this move, unless the snake grows.
    const std::size_t solid = grow ? body.size() : body.size() - 1;
    for (std::size_t i = 0; i < solid; ++i) {
        if (body[i] == head) {
            over = true;
            return;
        }
    }
    body.push_front(head);
    if (grow) {
        score += 10;
        if (!place_fruit()) {
            won = true;
            over = true;
        }
    } else {
        body.pop_back();
    }
}

std::string render(const Game& g) {
    const std::size_t w = static_cast<std::size_t>(g.width);
    const std::size_t h = static_cast<std::size_t>(g.height);
    std::vector<std::string> cells(h, std::string(w, ' '));
    auto put = [&](Point p, char c) {
        if (p.x >= 0 && p.y >= 0 && p.x < g.width && p.y < g.height)
            cells[static_cast<std::size_t>(p.y)][static_cast<std::size_t>(p.x)] = c;
    };
    put(g.fruit, '*');
    for (std::size_t i = g.body.size(); i-- > 0;) put(g.body[i], i == 0 ? 'O' : 'o');

    const std::string wall(w + 2, '#');
    std::string out = wall + "\n";
    for (const std::string& row : cells) out += "#" + row + "#\n";
    out += wall + "\n";

    std::string status = "SCORE = " + std::to_string(g.score);
    if (g.won) status += "   YOU WIN";
    else if (g.over) status += "   GAME OVER";
    status.resize(w + 2, ' ');  // same width every frame, so no old text is left behind
    out += status + "\n";
    return out;
}

}  // namespace snake
