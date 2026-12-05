import std;
import fan;

using grid_t = std::vector<std::vector<char>>;

constexpr bool is_corner(auto c) {
  return c && c == '#';
}

constexpr bool has_other_edges(const grid_t& grid, fan::vec2i p, fan::vec2i d) {
  return is_corner(grid[p.y][p.x])                      &&
         is_corner(fan::at(grid, p.offset_x(d.x * -1))) && 
         is_corner(fan::at(grid, p.offset_y(d.y * -1)));
}

constexpr int count_rects(const grid_t& grid, fan::vec2i pos) {
  int count = 0;
  for (auto c : fan::ray(grid, pos)) {
      count += has_other_edges(grid, c, c - pos);
  }
  return count * is_corner(grid[pos.y][pos.x]);
}

int main() {

  std::string file = fan::io::file::read("input.txt");

  fan::time::scope_timer_print s;

  grid_t grid = file
    | std::views::split('\n')
    | std::ranges::to<grid_t>();

  int count = 0;

  for (std::size_t y = 0; y < grid.size(); ++y) {
    for (std::size_t x = 0; x < grid[y].size(); ++x) {
      count += count_rects(grid, {x, y});
    }
  }
}
