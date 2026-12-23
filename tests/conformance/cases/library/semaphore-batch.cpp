/* cf-test
purpose = "Releasing multiple permits makes progress for multiple simultaneous waiters."
clauses = ["thread.sema.cnt", "thread.latch.class"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <latch>
#include <semaphore>
#include <thread>
int main() {
  std::counting_semaphore<4> ready(0);
  std::latch waiting(4);
  std::atomic<int> sum = 0;
  std::thread jobs[4];
  int n = 0;
  for (auto &t : jobs) {
    ++n;
    t = std::thread([&, n] {
      waiting.count_down();
      ready.acquire();
      sum.fetch_add(n);
    });
  }
  waiting.wait();
  ready.release(4);
  for (auto &t : jobs)
    t.join();
  return sum == 10 && !ready.try_acquire() ? 42 : 1;
}
