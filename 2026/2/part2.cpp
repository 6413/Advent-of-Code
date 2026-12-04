import std;
import fan;

std::unordered_map<char, int> map{
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5},
};

int calc_distance(const std::string& file_str)
{
  std::uint64_t distance = 0;
  char prev = 'r';
  for (char c : file_str)
  {
    auto diff = fan::math::modi(map[c] - map[prev], 6);
    diff += !diff * 6;
    distance += diff;
    prev = c;
  }
  return distance;
}

int main()
{
  std::string file_contents = fan::strip_newlines(fan::io::file::read("input.txt"));

  std::ranges::sort(file_contents);

  std::vector<std::string> colors = file_contents 
    | std::views::chunk_by(std::ranges::equal_to{})
    | std::ranges::to<std::vector<std::string>>();

  int best = 0;
  do {
    std::string permutation = colors | std::views::join | std::ranges::to<std::string>();
    best = std::max(best, calc_distance(permutation));
  } while(std::ranges::next_permutation(colors).found);

  fan::print(best);
}
