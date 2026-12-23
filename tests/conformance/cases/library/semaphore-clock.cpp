/* cf-test
purpose = "A user clock can raise a timeout exception without consuming a permit."
clauses = ["thread.sema.cnt"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <semaphore>
struct Clock {
  using duration = std::chrono::seconds;
  using time_point = std::chrono::time_point<Clock>;
  using rep = duration::rep;
  using period = duration::period;
  static constexpr bool is_steady = false;
  static time_point now() { throw 42; }
};
int main() {
  std::binary_semaphore s(0);
  try {
    s.try_acquire_until(Clock::time_point{});
  } catch (int n) {
    s.release();
    return s.try_acquire() ? n : 1;
  }
  return 2;
}
