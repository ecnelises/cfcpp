/* cf-test
purpose = "Convert a mutable reference to a read-only reference with the same address."
clauses = ["atomics.ref.ops", "atomics.ref.int"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
constexpr int run() {
  int n = 40;
  std::atomic_ref<int> x(n);
  std::atomic_ref<const int> y(x);
  x.fetch_add(2);
  if (y.address() != &n || x.address() != &n)
    return 1;
  return y.load();
}
static_assert(run() == 42);
int main() { return run(); }
