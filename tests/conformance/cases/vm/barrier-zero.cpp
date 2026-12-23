/* cf-test
purpose = "An arrival must decrement the barrier count."
clauses = ["thread.barrier.class"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <barrier>
#include <utility>
int main() {
  std::barrier x(2);
  x.arrive(0); // cf-fail
  return 0;
}
