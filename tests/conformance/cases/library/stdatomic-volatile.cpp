/* cf-test
purpose = "Use global operations with volatile _Atomic objects."
clauses = ["stdatomic.h.syn", "atomics.nonmembers"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdatomic.h>
int main() {
  volatile _Atomic(int) x(40);
  atomic_fetch_add(&x, 2);
  return ::atomic_load_explicit(&x, memory_order_acquire);
}
