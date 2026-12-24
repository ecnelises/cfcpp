/* cf-test
purpose = "Prefer a custom as_awaitable member"
clauses = ["exec.as.awaitable"]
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
struct Ready {
  int x;
  bool await_ready() const noexcept { return true; }
  void await_suspend(std::coroutine_handle<>) noexcept {}
  int await_resume() { return x; }
};
struct Custom {
  template <class P> Ready as_awaitable(P &p) { return {42}; }
};
Task f() { co_return co_await Custom{}; }
int main() {
  auto t = f();
  return t.result();
}
