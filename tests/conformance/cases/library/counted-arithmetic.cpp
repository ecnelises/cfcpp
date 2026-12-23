/* cf-test
purpose = "Track inverse count ordering and mixed differences across iterator movement"
clauses = ["counted.iter.nav","counted.iter.cmp","counted.iter.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int f() {
  int a[] = {20, 22, 5};
  std::counted_iterator i(a, 3);
  std::counted_iterator<const int *> j = i;
  auto p = 1 + i;
  auto t = p++;
  p -= 1;
  auto q = p--;
  j += 2;
  return j > i && i < j && j != p && q == t && j - p == 2 &&
                 std::default_sentinel - i == 3 &&
                 j - std::default_sentinel == -1
             ? j[-1] + *p
             : 0;
}
static_assert(f() == 42);
int main() { return f(); }
