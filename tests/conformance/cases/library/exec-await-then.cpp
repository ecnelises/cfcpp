/* cf-test
purpose = "Invoke a continuation on the result of an awaiter"
clauses = ["exec.connect", "exec.then"]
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
int main() {
  auto r = sync_wait(Ready{6} | then([](int n) { return n * 7; }));
  return std::get<0>(*r);
}
