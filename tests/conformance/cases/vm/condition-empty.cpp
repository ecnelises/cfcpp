/* cf-test
purpose = "A wait requires a locked mutex even when the predicate is true."
clauses = ["thread.condition.condvar"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <condition_variable>
int main() {
  std::condition_variable cv;
  std::unique_lock<std::mutex> lock;
  cv.wait(lock, [] { return true; }); // cf-fail
  return 0;
}
