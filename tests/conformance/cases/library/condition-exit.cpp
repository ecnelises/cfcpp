/* cf-test
purpose = "Transfer a unique lock to an exit notification."
clauses = ["thread.condition.nonmember", "basic.stc.thread"]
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
    std::notify_all_at_thread_exit(cv, std::move(l));
  });
  cv.wait(lock, [&] { return v; });
  t.join();
  return v;
}
