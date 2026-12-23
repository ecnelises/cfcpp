/* cf-test
purpose = "Access a vector through its member iterators"
clauses = ["range.access.begin","range.access.end"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <vector>
int main() {
  std::vector<int> v{42};
  static_assert(std::ranges::range<std::vector<int>>);
  return std::ranges::end(v) - std::ranges::begin(v) == 1
             ? *std::ranges::begin(v)
             : 0;
}
