/* cf-test
purpose = "Propagate an exception constructing the free retirement deleter without scheduling it."
clauses = ["saferecl.rcu.domain.func"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <rcu>
struct D {
  D() = default;
  D(const D &) = delete;
  D(D &&) { throw 42; }
  void operator()(int *p) { *p = 1; }
};
int main() {
  int n = 0;
  try {
    std::rcu_retire(&n, D{});
  } catch (int i) {
    std::rcu_barrier();
    return n ? 1 : i;
  }
  return 2;
}
