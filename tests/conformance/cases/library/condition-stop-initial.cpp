/* cf-test
purpose = "A previously requested stop evaluates each predicate once under the lock."
clauses = ["thread.condition.condvarany", "thread.condvarany.intwait"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
using namespace std::chrono_literals;
int main() {
  std::mutex m;
  std::condition_variable_any cv;
  std::stop_source source;
  source.request_stop();
  std::unique_lock l(m);
  int n = 0;
  bool first = cv.wait(l, source.get_token(), [&] {
    ++n;
    return false;
  });
  bool second = cv.wait_for(l, source.get_token(), 1s, [&] {
    ++n;
    return true;
  });
  return l.owns_lock() && !first && second && n == 2 ? 42 : 0;
}
