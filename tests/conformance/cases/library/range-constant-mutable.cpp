/* cf-test
purpose = "Supply a read-only iterator even when const member access is unavailable"
clauses = ["range.access.cbegin","range.access.cend"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
struct View {
  int *p;
  int *begin() { return p; }
  int *end() { return p + 1; }
};
int main() {
  int n = 42;
  View v{&n};
  auto i = std::ranges::cbegin(v);
  static_assert(!std::output_iterator<decltype(i), int>);
  return std::ranges::cend(v) - i == 1 ? *i : 0;
}
