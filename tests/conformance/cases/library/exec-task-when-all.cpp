/* cf-test
purpose = "Wait for several child tasks through one sender"
clauses = ["task.promise", "exec.when.all"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
task<int> g(int n) { co_return n; }
task<int> f() {
  auto [a, b] = co_await when_all(g(6), g(7));
  co_return a *b;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
