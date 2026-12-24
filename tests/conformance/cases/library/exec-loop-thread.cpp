/* cf-test
purpose = "Enqueue from another thread and finish from the receiver"
clauses = ["exec.run.loop.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <thread>

namespace ex = std::execution;
using namespace ex;
struct T {
  using receiver_concept = receiver_tag;
  int *p;
  run_loop *loop;
  void set_value() && noexcept {
    *p = 42;
    loop->finish();
  }
};
int main() {
  int x = 0;
  run_loop l;
  auto a = connect(schedule(l.get_scheduler()), T{&x, &l});
  std::thread t([&] { start(a); });
  l.run();
  t.join();
  return x;
}
