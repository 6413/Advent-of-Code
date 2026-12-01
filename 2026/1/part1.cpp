import fan;
import std;

struct pair {
  int val;
  int count;
};

int main()
{
  auto numbers = fan::io::file::read_lines<int>("input.txt");

  std::vector<pair> vec;
  
  for (auto num : numbers) {
    auto found = std::ranges::find_if(vec, [num](const auto& a) {
      return a.val == num;
    });
    /* num not found */
    if (found == vec.end()) {
      vec.emplace_back(pair{.val=num, .count=1});
    }
    else {
      ++found->count;
    }
  }
  std::ranges::sort(vec, [](const auto& a, const auto& b) {
    return a.count < b.count;
  });

  int mult = 1;
  constexpr auto n_ids_to_multiply = 3;
  for (int i = 0; i < n_ids_to_multiply; ++i) {
    mult *= vec[vec.size() - 1 - i].val;
  }
  fan::print(mult);
}