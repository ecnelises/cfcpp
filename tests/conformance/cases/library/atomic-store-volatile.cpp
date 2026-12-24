/* cf-test
purpose = "Volatile reductions perform integer and pointer updates and notify observers."
clauses = ["atomics.types.pointer", "atomics.types.int"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
int main() {
  int a[] = {0, 42, 4};
  volatile std::atomic<int *> p(a);
  p.store_max(a + 2);
  p.store_min(a + 1);
  volatile std::atomic<unsigned> v(6);
  std::atomic_store_or_explicit(&v, 8, std::memory_order_release);
  v.store_xor(2);
  v.store_add(30);
  v.notify_one();
  return v.load() == 42 ? *p.load() : 1;
}
