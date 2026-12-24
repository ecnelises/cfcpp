/* cf-test
purpose = "Translate an exception from await_resume into set_error"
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
  bool await_ready() const noexcept { return true; }
  void await_suspend(std::coroutine_handle<>) noexcept {}
  int await_resume() { throw x; }
};
int main() {
  try {
    sync_wait(Ready{42});
  } catch (int x) {
    return x;
  }
  return 1;
}
