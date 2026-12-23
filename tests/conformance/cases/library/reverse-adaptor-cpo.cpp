/* cf-test
purpose = "Swap and move elements via reverse iterators during constant evaluation"
clauses = ["reverse.iter.nonmember"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int f() {
  int a[] = {0, 42};
  std::reverse_iterator x(a + 2);
  std::ranges::iter_swap(x, x + 1);
  static_assert(noexcept(std::ranges::iter_move(x)));
  return std::ranges::iter_move(x + 1);
}
static_assert(f() == 42);
int main() { return f(); }
