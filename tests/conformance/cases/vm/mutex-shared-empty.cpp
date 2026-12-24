/* cf-test
purpose = "Unlocking shared ownership requires a reader."
clauses = ["thread.sharedmutex.class"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <shared_mutex>
int main() {
  std::shared_mutex m;
  m.unlock_shared(); // cf-fail
  return 0;
}
