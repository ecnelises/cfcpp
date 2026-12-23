/* cf-test
purpose = "A token from two phases ago is stale."
clauses = ["thread.barrier.class"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <barrier>
#include <utility>
int main() {
  std::barrier x(1);
  auto t = x.arrive();
  x.arrive_and_wait();
  x.wait(std::move(t)); // cf-fail
  return 0;
}
