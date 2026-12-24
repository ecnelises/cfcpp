/* cf-test
purpose = "Resume through the handle returned from await_suspend"
clauses = ["exec.connect", "expr.await"]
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
  bool await_ready() const noexcept { return false; }
  std::coroutine_handle<> await_suspend(std::coroutine_handle<> h) noexcept {
    return h;
  }
  int await_resume() { return x; }
};
int main() { return std::get<0>(*sync_wait(Ready{42})); }
