/* cf-test
purpose = "Check the memory order of an atomic weak pointer wait."
clauses = ["util.smartptr.atomic.weak"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
int main() {
  using P = std::weak_ptr<int>;
  std::atomic<P> a;
  P old;
  a.wait({}, std::memory_order_release); // cf-fail
  return 0;
}
