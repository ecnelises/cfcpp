/* cf-test
purpose = "Construct reverse iterators from a common bidirectional array range"
clauses = ["range.access.rbegin","range.access.rend"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
constexpr int f() {
  int a[] = {1, 41};
  auto i = std::ranges::rbegin(a);
  auto j = std::ranges::rend(a);
  return j - i == 2 ? *i + i[1] : 0;
}
static_assert(f() == 42);
int main() { return f(); }
