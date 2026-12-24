/* cf-test
purpose = "Use a member co_await overload on an rvalue"
clauses = ["exec.connect", "exec.awaitable"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <coroutine>
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Ready {
  int x;
  bool await_ready() const noexcept { return true; }
  void await_suspend(std::coroutine_handle<>) noexcept {}
  int await_resume() { return x; }
};
struct Input {
  int n;
  Ready operator co_await() && { return {n}; }
};
int main() { return std::get<0>(*sync_wait(Input{42})); }
