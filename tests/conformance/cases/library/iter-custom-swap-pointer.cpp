/* cf-test
purpose = "Exchange two dereferenced integers without throwing"
clauses = ["iterator.cust.swap"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
static_assert(noexcept(std::ranges::iter_swap((int *)nullptr, (int *)nullptr)));
int main() {
  int a = 2, b = 40;
  std::ranges::iter_swap(&a, &b);
  return a == 40 ? a + b : 0;
}
