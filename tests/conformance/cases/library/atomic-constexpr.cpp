/* cf-test
purpose = "Evaluate integral reductions, comparison, fences and flag operations at compile time."
clauses = ["atomics.types.int", "atomics.flag", "atomics.fences", "atomics.nonmembers"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
constexpr int run() {
  std::atomic<int> n{2};
  n.store_add(45);
  n.store_sub(7);
  std::atomic_store_max_explicit(&n, 42L, std::memory_order_release);
  n.store_and(63);
  int exp = 44;
  if (n.compare_exchange_strong(exp, 99) || exp != 42)
    return -1;
  std::atomic_thread_fence(std::memory_order_release);
  std::atomic_flag flag;
  std::atomic_flag_clear(&flag);
  if (flag.test_and_set() || !flag.test())
    return -2;
  n.notify_all();
  std::atomic_flag_notify_one(&flag);
  flag.wait(false);
  return n;
}
static_assert(run() == 42);
int main() { return run(); }
