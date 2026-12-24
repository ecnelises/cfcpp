/* cf-test
purpose = "Dispatch to a wrapped event loop"
clauses = ["exec.task.scheduler"]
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
int main() {
  Worker w;
  auto s = task_scheduler(w.scheduler());
  auto r = sync_wait(schedule(s) | then([&] { return w.here() ? 42 : 0; }));
  return std::get<0>(*r);
}
