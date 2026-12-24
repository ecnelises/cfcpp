/* cf-test
purpose = "Await an immediate sender inside a task"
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
task<int> f() { co_return co_await just(42); }
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
