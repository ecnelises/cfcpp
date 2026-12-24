/* cf-test
purpose = "Use a custom as_awaitable member during connection"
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
struct Tag {
  template <class P> Ready as_awaitable(P &p) const { return {42}; }
};
int main() { return std::get<0>(*sync_wait(Tag{})); }
