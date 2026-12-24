/* cf-test
purpose = "Propagate an unhandled stopped completion to the receiver"
clauses = ["exec.connect"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <coroutine>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Ready {
  int x;
  bool await_ready() const noexcept { return false; }
  template <class P>
  std::coroutine_handle<> await_suspend(std::coroutine_handle<P> h) noexcept {
    return h.promise().unhandled_stopped();
  }
  int await_resume() { return x; }
};
int main() { return sync_wait(Ready{3}) ? 1 : 42; }
