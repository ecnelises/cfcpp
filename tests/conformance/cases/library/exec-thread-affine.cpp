/* cf-test
purpose = "Resume a continuation on the original thread"
clauses = ["exec.affine"]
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
  auto main = std::this_thread::get_id();
  auto s =
      schedule(w.scheduler()) | then([&] { return w.here() ? 42 : 1; }) |
      affine |
      then([&](int i) { return std::this_thread::get_id() == main ? i : 2; });
  return std::get<0>(*sync_wait(s));
}
