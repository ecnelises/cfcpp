/* cf-test
purpose = "Use global aliases, memory orders, flag operations and fences."
clauses = ["stdatomic.h.syn", "atomics.flag"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdatomic.h>
int main() {
  atomic_flag f = ATOMIC_FLAG_INIT;
  if (::atomic_flag_test_and_set_explicit(&f, memory_order_acquire))
    return 1;
  if (!atomic_flag_test_and_set(&f))
    return 2;
  atomic_flag_clear_explicit(&f, memory_order_release);
  atomic_thread_fence(memory_order_acq_rel);
  ::atomic_signal_fence(memory_order_seq_cst);
  return atomic_flag_test_and_set(&f) ? 3 : 42;
}
