/* cf-test
purpose = "Move iterator navigation and indexing retain the underlying position"
clauses = ["move.iter.nav","move.iter.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int f() {
  int a[] = {40, 1, 2};
  auto i = std::make_move_iterator(a);
  auto x = i++;
  auto y = i--;
  i += 2;
  auto z = --i;
  i -= 1;
  return i + 2 == 2 + i && *y == 1 && z.base() == a + 1 ? *x + i[2] : 0;
}
static_assert(f() == 42);
int main() { return f(); }
