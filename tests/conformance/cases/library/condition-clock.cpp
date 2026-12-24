/* cf-test
purpose = "Reacquire a unique lock when reading the clock throws."
clauses = ["thread.condition.condvar"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
struct Deadline {
  using duration = std::chrono::milliseconds;
  using time_point = std::chrono::time_point<Deadline>;
  static constexpr bool is_steady = false;
  static time_point now() { throw 42; }
};
int main() {
  std::mutex m;
  std::condition_variable cv;
  std::unique_lock hold(m);
  try {
    cv.wait_until(hold, Deadline::time_point{});
  } catch (int n) {
    return hold.owns_lock() ? n : 0;
  }
  return 1;
}
