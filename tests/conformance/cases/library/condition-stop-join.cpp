/* cf-test
purpose = "A joining thread wakes a stop-aware wait as its owner is destroyed."
clauses = ["thread.condition.condvarany", "thread.condvarany.intwait", "thread.jthread.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
#include <thread>
std::condition_variable_any cv;
std::mutex m;
int value = 0;
void job(std::stop_token token) {
  std::unique_lock hold(m);
  bool received = cv.wait(hold, token, [] { return false; });
  if (!received && hold.owns_lock())
    value = 42;
}
int main() {
  {
    std::jthread worker(job);
  }
  return value;
}
