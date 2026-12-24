/* cf-test
purpose = "Preserve an ordinary awaitable"
clauses = ["exec.as.awaitable", "expr.await"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <coroutine>
#include <execution>

namespace ex = std::execution;
using namespace ex;
Task f() {
  co_await std::suspend_never{};
  co_return 42;
}
int main() {
  auto t = f();
  return t.result();
}
