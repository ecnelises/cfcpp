/* cf-test
purpose = "Await a single sender datum in a user coroutine"
clauses = ["exec.as.awaitable", "exec.with.awaitable.senders"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <execution>

namespace ex = std::execution;
using namespace ex;
Task f() { co_return co_await just(42); }
int main() {
  auto t = f();
  return t.result();
}
