/* cf-test
purpose = "Release a recursive mutex for a waiting predicate."
clauses = ["thread.condition.condvarany", "thread.condvarany.wait"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
#include <thread>
int main() {
  std::recursive_mutex m;
  std::condition_variable_any cv;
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
