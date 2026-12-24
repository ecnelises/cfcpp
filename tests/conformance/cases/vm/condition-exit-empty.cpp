/* cf-test
purpose = "An exit notification requires an owned lock."
clauses = ["thread.condition.nonmember"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <condition_variable>
int main() {
  std::condition_variable cv;
  std::unique_lock<std::mutex> lock;
  std::notify_all_at_thread_exit(cv, std::move(lock)); // cf-fail
  return 0;
}
