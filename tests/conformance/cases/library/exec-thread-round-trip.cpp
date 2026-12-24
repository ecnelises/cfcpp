/* cf-test
purpose = "Return to the originating thread after starting on another loop"
clauses = ["exec.on", "exec.run.loop.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <thread>
#include <tuple>
#include <utility>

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
  auto s = on(w.scheduler(), just() | then([&] { return w.here() ? 40 : 1; })) |
           then([&](int n) { return n + (w.here() ? 0 : 2); });
  return std::get<0>(*sync_wait(std::move(s)));
}
