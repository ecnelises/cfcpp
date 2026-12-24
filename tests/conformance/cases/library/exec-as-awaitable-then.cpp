/* cf-test
purpose = "Resume a coroutine from a continuation"
clauses = ["exec.as.awaitable", "exec.then"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <execution>

namespace ex = std::execution;
using namespace ex;
Task f() {
  auto n = co_await (just(7) | then([](int x) { return x * 6; }));
  co_return n;
}
int main() {
  auto t = f();
  return t.result();
}
