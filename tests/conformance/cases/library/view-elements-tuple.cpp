/* cf-test
purpose = "Select a later tuple element with cv-qualification preserved."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <tuple>
int main() {
  const std::tuple<int, long, int> a[]{{3, 5, 20}, {7, 11, 22}};
  auto v = std::views::elements<2>(a);
  static_assert(std::same_as<decltype(*v.begin()), const int&>);
  static_assert(std::same_as<std::ranges::range_value_t<decltype(v)>, int>);
  return v.front() + v.back();
}
