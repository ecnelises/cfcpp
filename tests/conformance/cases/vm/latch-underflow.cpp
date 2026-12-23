/* cf-test
purpose = "A decrement cannot exceed the latch count."
clauses = ["thread.latch.class"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <latch>
#include <utility>
int main() {
  std::latch x(3);
  x.count_down(4); // cf-fail
  return 0;
}
