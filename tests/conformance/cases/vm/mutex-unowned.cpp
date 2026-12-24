/* cf-test
purpose = "An ordinary mutex can be unlocked only by its owner."
clauses = ["thread.mutex.class"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <mutex>
int main() {
  std::mutex m;
  m.unlock(); // cf-fail
  return 0;
}
