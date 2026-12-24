/* cf-test
purpose = "Consume a result produced by another loop thread"
clauses = ["exec.spawn.future", "exec.run.loop.members"]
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
  simple_counting_scope s;
  auto f = spawn_future(schedule(w.scheduler()) |
                            then([&]() { return w.here() ? 42 : 1; }),
                        s.get_token());
  auto r = sync_wait(std::move(f));
  sync_wait(s.join());
  return std::get<0>(*r);
}
