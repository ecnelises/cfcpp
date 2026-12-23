/* cf-test
purpose = "A token must originate from the barrier on which it is consumed."
clauses = ["thread.barrier.class"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <barrier>
#include <utility>
int main() {
  std::barrier x(1), y(1);
  auto t = y.arrive();
  x.wait(std::move(t)); // cf-fail
  return 0;
}
