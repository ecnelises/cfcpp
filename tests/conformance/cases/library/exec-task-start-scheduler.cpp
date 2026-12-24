/* cf-test
purpose = "Expose the wrapped start scheduler inside a task"
clauses = ["task.promise", "exec.task.scheduler"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <concepts>
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
task<int> f() {
  auto a = co_await read_env(get_start_scheduler);
  static_assert(std::same_as<decltype(a), task_scheduler>);
  co_await schedule(a);
  co_return 42;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
