/* cf-test
purpose = "Sort a larger permutation with the range overload in a constant expression."
clauses = ["sort", "expr.const"]
mode = "run"
result = 42
*/
#include <algorithm>
constexpr int test() {
  int a[35] = {};
  for (int i = 0; i < 35; ++i)
    a[i] = i * 13 % 35;
  std::ranges::sort(a);
  for (int i = 0; i < 35; ++i)
    if (a[i] != i)
      return 0;
  return 42;
}
static_assert(test() == 42);
int main() { return test(); }
