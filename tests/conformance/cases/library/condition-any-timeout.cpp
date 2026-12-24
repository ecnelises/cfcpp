/* cf-test
purpose = "Report timeout with an arbitrary lock and check the predicate before waiting."
clauses = ["thread.condition.condvarany", "thread.condvarany.wait"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
using namespace std::chrono_literals;
int main() {
  std::condition_variable_any cv;
  std::mutex m;
  std::unique_lock l(m);
  auto s = cv.wait_for(l, 1ms);
  return s == std::cv_status::timeout && l.owns_lock() &&
                 cv.wait_for(l, 0ns, [] { return true; })
             ? 42
             : 0;
}
