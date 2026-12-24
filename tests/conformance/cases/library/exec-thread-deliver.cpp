/* cf-test
purpose = "Wait for two independent transfers to finish"
clauses = ["exec.when.all", "exec.continues.on"]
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
  auto s = when_all(continues_on(just(40), a.scheduler()),
                    continues_on(just(2), b.scheduler()));
  auto [x, y] = *std::this_thread::sync_wait(std::move(s));
  return x + y;
}
