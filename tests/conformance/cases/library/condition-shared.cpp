/* cf-test
purpose = "Temporarily release shared ownership and admit a writer."
clauses = ["thread.condition.condvarany", "thread.condvarany.wait", "thread.lock.shared"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
#include <shared_mutex>
#include <thread>
int main() {
  std::condition_variable_any cv;
  std::shared_mutex m;
  int val = 0;
  std::shared_lock lock(m);
  std::thread t([&] {
    std::unique_lock write(m);
    val = 42;
    cv.notify_all();
  });
  cv.wait(lock, [&] { return val != 0; });
  t.join();
  return lock.owns_lock() ? val : 0;
}
