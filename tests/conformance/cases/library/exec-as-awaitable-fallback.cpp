/* cf-test
purpose = "Preserve the category of a non-sender fallback"
clauses = ["exec.as.awaitable"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <execution>
#include <type_traits>
#include <utility>

namespace ex = std::execution;
using namespace ex;
Task f() { co_return co_await just(42); }
static_assert(std::is_same_v<
              decltype(as_awaitable(1, std::declval<Task::promise_type &>())),
              int &&>);
int main() {
  auto t = f();
  return t.result();
}
