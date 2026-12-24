/* cf-test
purpose = "Check the memory order of an atomic shared pointer load."
clauses = ["util.smartptr.atomic.shared"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
int main() {
  using P = std::shared_ptr<int>;
  std::atomic<P> a;
  P old;
  a.load(std::memory_order_release); // cf-fail
  return 0;
}
