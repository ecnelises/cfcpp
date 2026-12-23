/* cf-test
purpose = "A release requires a nonnegative counter update."
clauses = ["thread.sema.cnt"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <semaphore>
#include <utility>
int main() {
  std::binary_semaphore x(0);
  x.release(-1); // cf-fail
  return 0;
}
