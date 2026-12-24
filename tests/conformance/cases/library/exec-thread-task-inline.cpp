/* cf-test
purpose = "Resume directly on the worker when using an inline start scheduler"
clauses = ["task.promise", "exec.inline.scheduler"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <thread>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Worker {
  run_loop loop;
  std::thread thread;
  Worker() : thread([this] { loop.run(); }) {}
  ~Worker() {
    loop.finish();
    thread.join();
  }
  auto scheduler() { return loop.get_scheduler(); }
  bool here() const { return std::this_thread::get_id() == thread.get_id(); }
};
struct E {
  using start_scheduler_type = inline_scheduler;
};
task<int, E> f(Worker &w) {
  co_await schedule(w.scheduler());
  co_return w.here() ? 42 : 1;
}
int main() {
  Worker w;
  auto r = sync_wait(f(w));
  return std::get<0>(*r);
}
