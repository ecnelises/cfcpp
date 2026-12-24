/* cf-test
purpose = "Connect multiple awaitables to the same aggregate state"
clauses = ["exec.connect", "exec.when.all"]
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
  bool await_ready() const noexcept { return true; }
  void await_suspend(std::coroutine_handle<>) noexcept {}
  int await_resume() { return x; }
};
int main() {
  auto r = sync_wait(when_all(Ready{6}, Ready{7}));
  auto [x, y] = *r;
  return x * y;
}
