#include <ranges>
#include <vector>
int main() {
  auto values = std::views::iota(19, 22) |
                std::views::transform([](int n) { return n * 2; }) |
                std::ranges::to<std::vector<int>>();
  return values.back();
}
