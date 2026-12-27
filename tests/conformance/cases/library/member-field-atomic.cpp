/* cf-test
purpose = "Atomic compare-exchange preserves the null representation and a pointer to the first data member."
clauses = ["atomics.types.generic", "conv.mem"]
mode = "run"
result = 42
*/
#include <atomic>
struct S { int x, y; };
using P = int S::*;
int main() {
  std::atomic<P> a{};
  P expected = &S::x;
  if (a.load() || a.compare_exchange_strong(expected, &S::y) || expected)
    return 1;
  if (!a.compare_exchange_strong(expected, &S::x))
    return 2;
  S s{42, 1};
  P p = a.exchange(nullptr);
  return a.load() ? 3 : s.*p;
}
