/* cf-test
purpose = "Volatile flags and counters accept ordinary operands through the free functions."
clauses = ["atomics.types.int", "atomics.flag", "atomics.nonmembers"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
  volatile std::atomic_flag f;
  if (std::atomic_flag_test(&f) || std::atomic_flag_test_and_set(&f))
    return 1;
  f.wait(false);
  f.clear();
  std::atomic_flag_notify_all(&f);
  volatile std::atomic<long> a{8};
  std::atomic_store_explicit(&a, 30, std::memory_order_release);
  long expected = 30;
  if (!std::atomic_compare_exchange_weak(&a, &expected, 41))
    return 2;
  ++a;
  return std::atomic_load(&a);
}
