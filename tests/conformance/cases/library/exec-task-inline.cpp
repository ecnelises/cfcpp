/* cf-test
purpose = "Select an inline start scheduler from the environment"
clauses = ["task.class", "task.promise"]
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
struct E {
  using start_scheduler_type = inline_scheduler;
};
task<int, E> f() {
  auto a = co_await read_env(get_start_scheduler);
  static_assert(std::same_as<decltype(a), inline_scheduler>);
  co_await schedule(a);
  co_return 42;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
