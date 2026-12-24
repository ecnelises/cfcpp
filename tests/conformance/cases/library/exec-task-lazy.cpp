/* cf-test
purpose = "Move and start a lazy task"
clauses = ["task.state", "task.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int n;
task<int> f() {
  ++n;
  co_return 41;
}
int main() {
  auto t = f();
  if (n)
    return 1;
  auto other = std::move(t);
  auto r = sync_wait(std::move(other));
  return n + std::get<0>(*r);
}
