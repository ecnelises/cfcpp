/* cf-test
purpose = "Retain a move-only value returned by await_resume"
clauses = ["exec.connect"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <coroutine>
#include <execution>
#include <memory>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Ready {
  int x;
  bool await_ready() const noexcept { return true; }
  void await_suspend(std::coroutine_handle<>) noexcept {}
  std::unique_ptr<int> await_resume() { return std::make_unique<int>(x); }
};
int main() { return *std::get<0>(*sync_wait(Ready{42})); }
