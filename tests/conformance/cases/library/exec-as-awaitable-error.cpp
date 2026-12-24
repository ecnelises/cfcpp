/* cf-test
purpose = "Propagate an error completion to the awaiting coroutine"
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
  try {
    co_await just_error(42);
  } catch (int x) {
    co_return x;
  }
  co_return 1;
}
int main() {
  auto t = f();
  return t.result();
}
