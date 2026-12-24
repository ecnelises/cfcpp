/* cf-test
purpose = "Continue immediately when await_suspend returns false"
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
  bool await_suspend(std::coroutine_handle<>) noexcept { return false; }
  int await_resume() { return x; }
};
int main() { return std::get<0>(*sync_wait(Ready{42})); }
