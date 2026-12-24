/* cf-test
purpose = "Pack multiple sender datums in a tuple"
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
  auto [a, b] = co_await just(6, 7);
  co_return a *b;
}
int main() {
  auto t = f();
  return t.result();
}
