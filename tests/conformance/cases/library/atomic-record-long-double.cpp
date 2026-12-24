/* cf-test
purpose = "Fall back to a serialized operation for floating objects wider than an IR word."
clauses = ["atomics.types.float", "atomics.ref.float"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
  std::atomic<long double> a(1.0L);
  if (a.fetch_add(1.0L) != 1.0L)
    return 1;
  long double value = a.load();
  std::atomic_ref<long double> ref(value);
  long double old = 2.0L;
  if (!ref.compare_exchange_strong(old, 42.0L))
    return 2;
  return ref.load();
}
