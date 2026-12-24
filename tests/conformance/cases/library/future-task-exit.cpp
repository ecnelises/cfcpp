/* cf-test
purpose = "Store the task value immediately and release waiters at thread exit."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <future>
#include <thread>
using namespace std::chrono_literals;
int main() {
  std::packaged_task<int(int)> task([](int n) { return n + 2; });
  auto f = task.get_future();
  bool delayed = false;
  std::thread t([&] {
    task.make_ready_at_thread_exit(40);
    delayed = f.wait_for(0ms) == std::future_status::timeout;
  });
  t.join();
  return delayed ? f.get() : 0;
}
