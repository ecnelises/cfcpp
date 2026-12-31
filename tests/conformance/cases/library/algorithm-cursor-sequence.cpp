/* cf-test
purpose = "Fill, generate and reverse a subrange without overwriting either sentinel."
clauses = ["alg.generate", "alg.fill", "alg.reverse"]
hosted = true
mode = "run"
result = 42
*/
#include <algorithm>
constexpr int check() {
  int a[] = {7, 0, 0, 0, 8};
  std::fill(a + 1, a + 4, 9);
  if (a[0] != 7 || a[4] != 8 || a[2] != 9) return 1;
  int x = 12;
  std::generate(a + 1, a + 4, [&] { return ++x; });
  int b[3] = {};
  if (std::reverse_copy(a + 1, a + 4, b) != b + 3) return 2;
  if (b[0] != 15 || b[2] != 13 || a[0] != 7 || a[4] != 8) return 3;
  return b[0] + b[1] + b[2];
}
static_assert(check() == 42);
int main() { return check(); }
