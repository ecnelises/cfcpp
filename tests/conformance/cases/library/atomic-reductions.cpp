/* cf-test
purpose = "All integral reduction families update the same value in a constant expression."
clauses = ["atomics.ref.int", "atomics.types.int", "atomics.nonmembers"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
constexpr int test() {
  std::atomic<unsigned char> a(255);
  std::atomic_store_add_explicit(&a, 1, std::memory_order_relaxed);
  if (a != 0)
    return 1;
  std::atomic_store_sub(&a, 1);
  std::atomic_store_and_explicit(&a, 0x33, std::memory_order_release);
  std::atomic_store_xor(&a, 0x19);
  std::atomic_store_or(&a, 0x80);
  if (a != 0xaa)
    return 2;
  auto value = a.load();
  std::atomic_ref<unsigned char> ref(value);
  ref.store_min(41);
  ref.store_or(2);
  ref.store_xor(1);
  ref.store_max(40);
  ref.store_and(63);
  return ref.load();
}
static_assert(test() == 42);
int main() { return test(); }
