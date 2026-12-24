/* cf-test
purpose = "Start children on separate loop threads"
clauses = ["exec.when.all", "exec.starts.on"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <thread>
#include <utility>

namespace ex = std::execution;
using namespace ex;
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
  Worker a, b;
  auto s = when_all(starts_on(a.scheduler(),
                              just() | then([&] { return a.here() ? 40 : 0; })),
                    starts_on(b.scheduler(),
                              just() | then([&] { return b.here() ? 2 : 0; })));
  auto [x, y] = *std::this_thread::sync_wait(std::move(s));
  return x + y;
}
