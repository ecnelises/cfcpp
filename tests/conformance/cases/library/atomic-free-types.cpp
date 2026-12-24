/* cf-test
purpose = "Non-deduced operands convert after selecting an atomic specialization."
clauses = ["atomics.nonmembers", "atomics.types.pointer"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
  std::atomic<long> x(1);
  std::atomic_store<long>(&x, 2);
  if (std::atomic_exchange(&x, 3u) != 2)
    return 1;
  long expected = 1;
  if (std::atomic_compare_exchange_strong(&x, &expected, 40) || expected != 3)
    return 2;
  if (!std::atomic_compare_exchange_weak(&x, &expected, 42u))
    return 3;
  int a[] = {5, 42};
  std::atomic<int *> p(nullptr);
  std::atomic_store(&p, a);
  if (std::atomic_fetch_add(&p, 1) != a ||
      *std::atomic_exchange(&p, nullptr) != 42)
    return 4;
  return std::atomic_load<long>(&x);
}
