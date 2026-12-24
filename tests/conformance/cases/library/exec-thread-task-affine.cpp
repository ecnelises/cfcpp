/* cf-test
purpose = "Return from a worker to the initial scheduler"
clauses = ["task.promise", "exec.affine"]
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
task<int> f(Worker &w) {
  auto id = std::this_thread::get_id();
  auto n = co_await (schedule(w.scheduler()) |
                     then([&] { return w.here() ? 42 : 1; }));
  co_return id == std::this_thread::get_id() ? n : 2;
}
int main() {
  Worker w;
  auto r = sync_wait(f(w));
  return std::get<0>(*r);
}
