import std;
import fan;

#include <fan/utils/utility.h>

using grid_t = std::vector<std::vector<char>>;

bool is_corner(auto c) {
  return c == '#';
}

bool has_other_edges(const grid_t& grid, fan::vec2i p, fan::vec2i d) {
  return is_corner(grid[p.y][p.x])                      &&
         is_corner(fan::at(grid, p.offset_x(d.x * -1))) && 
         is_corner(fan::at(grid, p.offset_y(d.y * -1)));
}

bool is_rsquare(const grid_t& grid, fan::vec2 top_left, fan::vec2 top_right) {
  fan::vec2 len = (top_right - top_left);
  f32_t ang = len.angle();

  if (ang < 0 || ang > fan::math::half_pi || (!len.x && !len.y)) {
    return false;
  }

  fan::vec2 bottom_right = top_right + fan::vec2{-len.y, len.x};
  fan::vec2 bottom_left = bottom_right + fan::vec2{-len.x, -len.y};

  if (ang == fan::math::half_pi && (bottom_right.x < top_left.x || bottom_right.y < top_left.y)) {
    return false;
  }

  bool is_square = is_corner(fan::at(grid, top_left)) &&
         is_corner(fan::at(grid, top_right)) &&
         is_corner(fan::at(grid, bottom_right)) &&
         is_corner(fan::at(grid, bottom_left));

  //if (is_square) {
  //  fan_print(top_left, top_right, bottom_left, bottom_right);
  //}

  return is_square;
}

int count_squares(const grid_t& grid, fan::vec2i pos) {
  if (!is_corner(grid[pos.y][pos.x])) {
    return false;
  }
  int count = 0;
  
  for (std::size_t y = pos.y; y < grid.size(); ++y) {
    for (std::size_t x = pos.x; x < grid[y].size(); ++x) {
       count += is_rsquare(grid, pos, {x, y});
    }
  }

  return count;
}

void do_square_counting(const std::string& c, int expect = 0) {
    grid_t grid = c
      | std::views::split('\n')
      | std::ranges::to<grid_t>();

    int count = 0;

    for (std::size_t y = 0; y < grid.size(); ++y) {
      for (std::size_t x = 0; x < grid[y].size(); ++x) {
        count += count_squares(grid, {x, y});
      }
    }

    if (expect != 0) {
      if (count != expect) {
        fan::print(fan::paint(fan::colors::red, "FAIL"), "expect=", expect, "was=", count);
      }
      else {
        fan::print(fan::paint(fan::colors::green, "SUCCESS"), count);
      }
    }
}

void run_tests() {
   
  std::vector<std::string> one_square{
    R"(
#...#
.....
.....
.....
#...#)",R"(
.#...
....#
.....
#....
...#.)", R"(
..#..
.....
#...#
.....
..#..)", R"(
....#..
.......
#......
.......
......#
.......
..#....)"
  };

  for (auto& v : one_square) {
    do_square_counting(v, 1);
  }

  std::vector<std::string> six_square{
R"(
#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)", R"(
..#....
....#..
.#....#
...#...
#....#.
..#....
....#..)"
};
    for (auto& v : six_square) {
      do_square_counting(v, 6);
    }

std::vector<std::string> five_square{
R"(
#.###
.##.#
##.##
.#.#.
.##.#)"
};
    for (auto& v : five_square) {
      do_square_counting(v, 5);
    }

std::vector<std::string> one_hundered_ninety_six_square{
R"(
#######
#######
#######
#######
#######
#######
#######)"
};

   for (auto& v : one_hundered_ninety_six_square) {
      do_square_counting(v, 196);
    }

}

int main() {
  fan::time::scope_timer_print p{};
//  run_tests();
  std::string file = fan::io::file::read("input.txt");

  grid_t grid = file
    | std::views::split('\n')
    | std::ranges::to<grid_t>();

  int count = 0;

  for (std::size_t y = 0; y < grid.size(); ++y) {
    for (std::size_t x = 0; x < grid[y].size(); ++x) {
      count += count_squares(grid, {x, y});
    }
  }
  
  fan::print(count);
}
