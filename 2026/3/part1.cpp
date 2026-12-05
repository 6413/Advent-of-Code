import std;
import fan;

using grid_t = std::vector<std::vector<char>>;

bool is_corner(char c) {
  return c == '#';
}

bool has_other_edges(const grid_t& grid, fan::vec2i p, fan::vec2i distance) {
  auto c = grid[p.y][p.x];

  if (!is_corner(c)) {
    return false;
  }

  auto xcand0 = fan::at(grid, p + fan::vec2i{distance.x * -1, 0});
  bool has_x = (xcand0 && is_corner(*xcand0));

  auto ycand0 = fan::at(grid, p + fan::vec2i{0, distance.y * -1});
  bool has_y = (ycand0 && is_corner(*ycand0));

  return has_x && has_y;
}

int count = 0;

bool is_rect(const grid_t& grid, fan::vec2i pos)
{
  if (!is_corner(grid[pos.y][pos.x])) {
    return false;
  }

  for (auto c : fan::ray(grid, pos, 1)) {
    if (is_corner(grid[c.y][c.x])) {
      count += has_other_edges(grid, c, c - pos);
    }
  }
}

int main()
{
  std::string file = fan::io::file::read("input.txt");
  grid_t grid = file
    | std::views::split('\n')
    | std::ranges::to<grid_t>();

  for (std::size_t y = 0; y < grid.size(); ++y) {
    for (std::size_t x = 0; x < grid[y].size(); ++x) {
      is_rect(grid, {x, y});
    }
  }
  
  fan::print(count);
}
