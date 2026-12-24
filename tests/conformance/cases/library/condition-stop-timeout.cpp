/* cf-test
purpose = "Cancel a timed wait while holding the notifying mutex."
clauses = ["thread.condition.condvarany", "thread.condvarany.intwait"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
#include <thread>
using namespace std::chrono_literals;
int main() {
  std::mutex m;
  std::condition_variable_any cv;
  std::stop_source s;
  std::unique_lock lock(m);
  std::thread t([&] {
    std::unique_lock l(m);
    s.request_stop();
  });
  bool ok = cv.wait_for(lock, s.get_token(), 1s, [] { return false; });
  t.join();
  return !ok && lock.owns_lock() && s.stop_requested() ? 42 : 0;
}
