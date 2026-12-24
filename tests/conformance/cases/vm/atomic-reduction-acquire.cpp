/* cf-test
purpose = "Reject acquire semantics on a non-value-returning reduction."
clauses = ["atomics.types.int", "atomics.types.memop"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <atomic>
int main() {
  std::atomic<int> a{5};
  a.store_add(7, std::memory_order_acquire); // cf-fail
  return 0;
}
