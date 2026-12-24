/* cf-test
purpose = "Move an owned result into the awaiting coroutine"
clauses = ["exec.as.awaitable"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <execution>
#include <memory>

namespace ex = std::execution;
using namespace ex;
Task f() {
  auto p = co_await just(std::make_unique<int>(42));
  co_return *p;
}
int main() {
  auto t = f();
  return t.result();
}
