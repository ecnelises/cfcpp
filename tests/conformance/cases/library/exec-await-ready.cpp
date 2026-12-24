/* cf-test
purpose = "Deliver an immediately ready awaiter as a sender"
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
static_assert(sender<Ready>);
int main() {
  auto r = sync_wait(Ready{42});
  return std::get<0>(*r);
}
