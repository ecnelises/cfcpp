/* cf-test
purpose = "Keep a prvalue standard container alive during traversal of its elements."
clauses = ["range.join.overview", "range.join.iterator"]
[cxx20]
mode = "diagnose"
code = "E.type.binary"
[cxx23]
mode = "run"
result = 42
hosted = true
[cxx26]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <array>
int main() {
  int a[]{1, 3, 5};
  auto v = a | std::views::transform([](int i) { return std::array<int, 2>{i, i+1}; })
             | std::views::join; // cf-fail
  static_assert(!std::ranges::range<const decltype(v)>);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  int n = 0;
  for (int i : v) n = 10 * n + i;
  return n == 123456 ? 42 : 1;
}
