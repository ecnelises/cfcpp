/* cf-test
purpose = "Reacquire a user lock when the absolute timeout clock throws."
clauses = ["thread.condition.condvarany", "thread.condvarany.wait"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
#include <thread>
struct Watch {
  using duration = std::chrono::milliseconds;
  using time_point = std::chrono::time_point<Watch>;
  static constexpr bool is_steady = false;
  static time_point now() { throw 42; }
};
struct Gate {
  bool locked = true;
  int count = 0;
  void lock() {
    ++count;
    locked = true;
  }
  void unlock() { locked = false; }
};
int main() {
  std::condition_variable_any cv;
  Gate lock;
  try {
    cv.wait_until(lock, Watch::time_point{});
  } catch (int n) {
    return lock.locked && lock.count == 1 ? n : 0;
  }
  return 1;
}
