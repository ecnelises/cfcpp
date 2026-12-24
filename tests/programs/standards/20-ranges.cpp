#include <algorithm>
#include <ranges>
#include <vector>
int main() {
  std::vector<int> values{9, 22, 20, 1};
  std::ranges::sort(values);
  auto even = values | std::views::filter([](int n) { return n % 2 == 0; });
  int total = 0;
  for (int n : even) {
    if (total == 0 && n != 20)
      return 1;
    total += n;
  }
  return total;
}
