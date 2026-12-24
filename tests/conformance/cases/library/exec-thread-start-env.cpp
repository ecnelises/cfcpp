/* cf-test
purpose = "Read the start scheduler on the associated worker thread"
clauses = ["exec.starts.on", "exec.get.start.scheduler"]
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
  auto s =
      starts_on(w.scheduler(), read_env(get_start_scheduler)) |
      then([&](auto sch) { return sch == w.scheduler() && w.here() ? 42 : 0; });
  return std::get<0>(*sync_wait(std::move(s)));
}
