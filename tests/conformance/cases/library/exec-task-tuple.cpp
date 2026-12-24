/* cf-test
purpose = "Await multiple values in a task"
clauses = ["task.promise", "exec.as.awaitable"]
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
task<int> f() {
  auto [a, b] = co_await just(6, 7);
  co_return a *b;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
