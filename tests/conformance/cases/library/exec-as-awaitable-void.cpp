/* cf-test
purpose = "Await a completion without any value"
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
  co_await just();
  co_return 42;
}
int main() {
  auto t = f();
  return t.result();
}
