/* cf-test
purpose = "Require a protection region in the calling thread."
clauses = ["saferecl.rcu.domain.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <rcu>
int main() {
  auto &dom = std::rcu_default_domain();
  dom.lock();
  dom.unlock();
  dom.unlock(); // cf-fail
  return 1;
}
