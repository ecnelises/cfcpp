/* cf-test
purpose = "An ordinary mutex cannot be locked twice by its owner."
clauses = ["thread.mutex.class"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <mutex>
int main() {
  std::mutex m;
  m.lock();
  m.lock(); // cf-fail
  return 0;
}
