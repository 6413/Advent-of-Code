import std;
import fan;

int main()
{
  auto file_str = fan::strip_newlines(fan::io::file::read("input.txt"));
  std::unordered_map<char, int> map{
     {'r', 0},
     {'o', 1},
     {'y', 2},
     {'g', 3},
     {'b', 4},
     {'v', 5},
  };

  std::uint64_t distance = 0;
  char prev = 'r';
  for (char c : file_str)
  {
    auto diff = fan::math::modi(map[c] - map[prev], 6);
    if (diff == 0) {
      diff = 6;
    }
    distance += diff;
    prev = c;
  }
  fan::print(distance);
}
