/* cf-test
purpose = "Wait for an eager operation on a worker thread"
clauses = ["exec.spawn", "exec.scope.simple.counting"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <thread>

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
  simple_counting_scope s;
  Worker w;
  int x = 0;
  spawn(schedule(w.scheduler()) | then([&]() noexcept { x = 42; }),
        s.get_token());
  sync_wait(s.join());
  return x;
}
