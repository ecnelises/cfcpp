/* cf-test
purpose = "Reject release semantics on the failure path of a shared pointer comparison."
clauses = ["util.smartptr.atomic.shared"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
int main() {
  using P = std::shared_ptr<int>;
  std::atomic<P> a;
  P old;
  auto order = std::memory_order_acq_rel;
  a.compare_exchange_weak(old, {}, order, order); // cf-fail
  return 0;
}
