/* cf-test
purpose = "Allow notification when converting a far-future date to the clock period would overflow the scale factor."
clauses = ["thread.condition.condvar", "thread.req.timing"]
hosted = true
mode = "run"
result = 42
*/
#include <chrono>
#include <condition_variable>
#include <thread>
int main() {
  std::mutex m;
  std::condition_variable cv;
  std::unique_lock hold(m);
  int n = 0;
  std::thread worker([&] {
    std::unique_lock l(m);
    n = 42;
    cv.notify_one();
  });
  using namespace std::chrono;
  using LongTick = duration<long long, std::exa>;
  auto result =
      cv.wait_until(hold, time_point<steady_clock, LongTick>(LongTick(2)));
  while (!n)
    cv.wait(hold);
  worker.join();
  return result == std::cv_status::no_timeout && hold.owns_lock() ? n : 1;
}
