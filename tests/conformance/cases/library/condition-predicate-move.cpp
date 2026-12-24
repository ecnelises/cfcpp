/* cf-test
purpose = "Move a noncopyable predicate and test it again after timeout."
clauses = ["thread.condition.condvar"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
using namespace std::chrono_literals;
struct P {
  int *n;
  P(int &v) : n(&v) {}
  P(const P &) = delete;
  P(P &&) = default;
  bool operator()() { return ++*n == 2; }
};
int main() {
  std::condition_variable cv;
  std::mutex m;
  std::unique_lock hold(m);
  int checks = 0;
  bool ready = cv.wait_for(hold, -2ms, P(checks));
  return ready && checks == 2 && hold.owns_lock() ? 42 : 1;
}
