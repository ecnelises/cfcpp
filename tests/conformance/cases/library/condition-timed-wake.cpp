/* cf-test
purpose = "A notification before the deadline returns no_timeout."
clauses = ["thread.condition.condvar"]
mode = "run"
result = 42
hosted = true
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
  auto result = cv.wait_until(hold, std::chrono::steady_clock::now() +
                                        std::chrono::seconds(20));
  while (!n)
    cv.wait(hold);
  worker.join();
  return result == std::cv_status::no_timeout && hold.owns_lock() ? n : 1;
}
