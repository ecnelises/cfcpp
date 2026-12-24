/* cf-test
purpose = "Hold a coroutine suspended until a queue is drained"
clauses = ["exec.as.awaitable", "exec.run.loop"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "awaitable_task.hpp"
#include <execution>

namespace ex = std::execution;
using namespace ex;
Task f(run_loop &l) {
  co_await schedule(l.get_scheduler());
  co_return 42;
}
int main() {
  run_loop l;
  auto t = f(l);
  if (t.h.done())
    return 1;
  l.finish();
  l.run();
  return t.result();
}
