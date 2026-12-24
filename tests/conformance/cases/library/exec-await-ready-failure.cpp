/* cf-test
purpose = "Capture a failed readiness query"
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
  bool await_ready() const { throw x; }
  void await_suspend(std::coroutine_handle<>) noexcept {}
  int await_resume() { return x; }
};
int main() {
  try {
    sync_wait(Ready{42});
  } catch (int n) {
    return n;
  }
  return 1;
}
