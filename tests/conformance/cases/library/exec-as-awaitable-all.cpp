/* cf-test
purpose = "Join multiple completions in an await expression"
clauses = ["exec.as.awaitable", "exec.when.all"]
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
  auto [a, b] = co_await when_all(just(7), just(6));
  co_return a *b;
}
int main() {
  auto t = f();
  return t.result();
}
