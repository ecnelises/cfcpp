/* cf-test
purpose = "Delay readiness until both earlier and later thread-local objects have been destroyed."
clauses = ["futures.promise", "futures.unique.future", "basic.stc.thread"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <future>
#include <thread>
using namespace std::chrono_literals;
struct Finish {
  int *value;
  ~Finish() { *value += 2; }
};
int main() {
  int n = 0;
  std::promise<int> p;
  auto f = p.get_future();
  std::promise<void> start;
  auto g = start.get_future();
  std::promise<void> done;
  auto h = done.get_future();
  std::thread worker([&] {
    static thread_local Finish first{&n};
    (void)first;
    p.set_value_at_thread_exit(38);
    static thread_local Finish last{&n};
    (void)last;
    start.set_value();
    h.wait();
  });
  g.wait();
  bool blocked = f.wait_for(0ns) == std::future_status::timeout;
  done.set_value();
  int value = f.get();
  int result = n + value;
  worker.join();
  return blocked ? result : 1;
}
