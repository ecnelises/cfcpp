/* cf-test
purpose = "Compare, replace and wait on trivially copyable records during constant evaluation."
clauses = ["atomics.types.operations", "atomics.wait"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
struct Pair {
  int a;
  double b;
};
constexpr int test() {
  std::atomic<Pair> x(Pair{1, 2});
  Pair expected{1, 2};
  if (!x.compare_exchange_strong(expected, Pair{42, -0.}))
    return 1;
  if (x.compare_exchange_weak(expected, Pair{4, 5}))
    return 2;
  if (expected.a != 42)
    return 3;
  Pair old = x.exchange({5, 8});
  x.store({1, 7});
  x.wait({5, 8});
  return old.a;
}
static_assert(test() == 42);
int main() { return test(); }
