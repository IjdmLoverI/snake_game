// Plain assert tests for the snake rules. Asserts stay on in every build type.
#undef NDEBUG
#include <cassert>
#include <cstdio>

#include "snake.hpp"

using namespace snake;

static bool on_body(const Game& g, Point p) {
    for (const Point& b : g.body)
        if (b == p) return true;
    return false;
}

// Start state is defined: three cells, moving right, fruit on a free cell.
static void start_state() {
    Game g(40, 20, 1);
    assert(g.body.size() == 3);
    assert(g.dir == Dir::Right);
    assert(!g.over);
    assert(!on_body(g, g.fruit));
    g.step();
    assert(g.body.front() == (Point{21, 10}));
}

// Walls: the last free column is safe, the next cell is the wall.
static void walls_are_exact() {
    Game g(10, 5, 1);
    g.body = {{8, 2}, {7, 2}, {6, 2}};
    g.fruit = {0, 0};
    g.step();  // head at x = 9, the last free cell
    assert(!g.over);
    g.step();  // x = 10 is the wall
    assert(g.over);

    Game t(10, 5, 1);
    t.body = {{3, 0}, {3, 1}, {3, 2}};
    t.dir = t.pending = Dir::Up;
    t.fruit = {9, 4};
    t.step();  // y = -1 is the wall
    assert(t.over);

    Game b(10, 5, 1);
    b.body = {{3, 3}, {3, 2}, {3, 1}};
    b.dir = b.pending = Dir::Down;
    b.fruit = {9, 0};
    b.step();  // y = 4, last free row
    assert(!b.over);
    b.step();  // y = 5 is the wall
    assert(b.over);

    Game l(10, 5, 1);
    l.body = {{1, 2}, {2, 2}, {3, 2}};
    l.dir = l.pending = Dir::Left;
    l.fruit = {9, 4};
    l.step();  // x = 0, first free cell
    assert(!l.over);
    l.step();  // x = -1 is the wall
    assert(l.over);
}

// Turning straight back is ignored, even twice inside one tick.
static void no_reverse() {
    Game g(40, 20, 1);
    g.turn(Dir::Left);
    g.step();
    assert(!g.over);
    assert(g.body.front() == (Point{21, 10}));

    Game h(40, 20, 1);
    h.turn(Dir::Up);
    h.turn(Dir::Left);  // would be a reverse of the move that is still current
    h.step();
    assert(!h.over);
    assert(h.dir == Dir::Up);
}

// The tail has no size limit of 100 any more.
static void long_snake() {
    Game g(200, 3, 1);
    g.body.clear();
    for (int i = 0; i < 150; ++i) g.body.push_back({150 - i, 1});
    g.fruit = {151, 1};
    g.step();
    assert(!g.over);
    assert(g.body.size() == 151);
    assert(g.score == 10);
    for (std::size_t i = 0; i < g.body.size(); ++i) assert(g.body[i].x == 151 - static_cast<int>(i));
}

// Fruit never lands on the snake or outside the field, over many games.
static void fruit_placement() {
    for (std::uint32_t seed = 0; seed < 200; ++seed) {
        Game g(8, 4, seed);
        for (int i = 0; i < 20; ++i) {
            assert(g.fruit.x >= 0 && g.fruit.x < g.width);
            assert(g.fruit.y >= 0 && g.fruit.y < g.height);
            assert(!on_body(g, g.fruit));
            assert(g.place_fruit());
        }
    }
}

// Eating adds ten points and one cell; a full field is a win, not a crash.
static void eating_and_winning() {
    Game g(10, 5, 3);
    g.body = {{4, 2}, {3, 2}, {2, 2}};
    g.fruit = {5, 2};
    g.step();
    assert(g.score == 10);
    assert(g.body.size() == 4);
    assert(!on_body(g, g.fruit));

    Game w(3, 1, 1);
    w.body = {{1, 0}, {0, 0}};
    w.fruit = {2, 0};
    w.step();
    assert(w.won && w.over);
    assert(w.body.size() == 3);
}

// Moving into the cell the tail just left is fine; hitting the body is not.
static void self_collision() {
    Game g(10, 10, 1);
    g.body = {{2, 2}, {2, 3}, {3, 3}, {3, 2}};  // a tight square
    g.dir = g.pending = Dir::Up;
    g.fruit = {9, 9};
    g.turn(Dir::Right);
    g.step();  // head goes to (3,2), where the tail is moving away from
    assert(!g.over);

    Game h(10, 10, 1);
    h.body = {{2, 2}, {2, 3}, {3, 3}, {3, 2}, {4, 2}};
    h.dir = h.pending = Dir::Up;
    h.fruit = {9, 9};
    h.turn(Dir::Right);
    h.step();  // (3,2) is still body
    assert(h.over);
}

// The picture has the same size every frame and shows the snake and the fruit.
static void render_shape() {
    Game g(40, 20, 1);
    const std::string a = render(g);
    g.over = true;
    const std::string b = render(g);
    auto lines = [](const std::string& s) {
        std::size_t n = 0;
        for (char c : s) n += (c == '\n');
        return n;
    };
    assert(lines(a) == 23 && lines(b) == 23);
    assert(a.size() == b.size());
    assert(a.find('O') != std::string::npos);
    assert(a.find('*') != std::string::npos);
    assert(b.find("GAME OVER") != std::string::npos);
    assert(a.substr(0, 42) == std::string(42, '#'));
}

int main() {
    start_state();
    walls_are_exact();
    no_reverse();
    long_snake();
    fruit_placement();
    eating_and_winning();
    self_collision();
    render_shape();
    std::puts("all snake tests passed");
    return 0;
}
