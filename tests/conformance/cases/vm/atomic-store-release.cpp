/* cf-test
purpose = "Reject an acquire-release store through the volatile overload."
clauses = ["atomics.types.operations"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <atomic>
int main() {
  volatile std::atomic<int> a{5};
  a.store(7, std::memory_order_acq_rel); // cf-fail
  return 0;
}
