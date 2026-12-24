/* cf-test
purpose = "Reacquire a unique lock after notification under the same mutex."
clauses = ["thread.condition.condvar"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
#include <thread>
int main() {
  std::mutex m;
  std::condition_variable cv;
  int v = 0;
  std::unique_lock lock(m);
  std::thread t([&] {
    std::unique_lock l(m);
    v = 42;
    cv.notify_one();
  });
  cv.wait(lock, [&] { return v; });
  t.join();
  return v;
}
