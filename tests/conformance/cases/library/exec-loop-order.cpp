/* cf-test
purpose = "Execute queued completions in submission order"
clauses = ["exec.run.loop.members"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct T {
  using receiver_concept = receiver_tag;
  int *p;
  int n;
  void set_value() && noexcept { *p = 10 * *p + n; }
};
int main() {
  int x = 0;
  run_loop l;
  auto s = schedule(l.get_scheduler());
  auto a = connect(s, T{&x, 4});
  auto b = connect(s, T{&x, 2});
  start(a);
  start(b);
  l.finish();
  l.run();
  return x;
}
