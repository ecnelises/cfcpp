/* cf-test
purpose = "Atomic pointer reductions take a difference or a pointer according to the operation."
clauses = ["atomics.types.pointer", "atomics.nonmembers"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
constexpr int run() {
  int a[] = {1, 42, 3};
  std::atomic<int *> x(a);
  std::atomic_store_add(&x, 2);
  if (x.fetch_min(a + 1) != a + 2)
    return 1;
  return *x.load();
}
static_assert(run() == 42);
int main() { return run(); }
