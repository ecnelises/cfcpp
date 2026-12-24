/* cf-test
purpose = "Forward the receiver environment to the customization"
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
struct Custom {
  template <class P> Ready as_awaitable(P &p) const {
    auto e = get_env(p);
    return {get_scheduler(e) == get_start_scheduler(e) ? 42 : 0};
  }
};
int main() { return std::get<0>(*sync_wait(Custom{})); }
