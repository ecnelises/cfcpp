/* cf-test
purpose = "Reuse a suspension point for several operations"
clauses = ["exec.as.awaitable"]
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
  int n = 0;
  for (int i = 0; i < 6; ++i)
    n += co_await just(7);
  co_return n;
}
int main() {
  auto t = f();
  return t.result();
}
