/* cf-test
purpose = "Forward a stopped completion without entering a catch handler"
clauses = ["exec.as.awaitable", "exec.with.awaitable.senders"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <coroutine>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Task {
  struct promise_type : with_awaitable_senders<promise_type> {
    int value = 0;
    std::coroutine_handle<> unhandled_stopped() noexcept {
      value = 42;
      return std::noop_coroutine();
    }
    Task get_return_object() noexcept {
      return Task{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int n) noexcept { value = n; }
    void unhandled_exception() noexcept { value = -1; }
  };
  std::coroutine_handle<promise_type> h;
  ~Task() { h.destroy(); }
  int result() const { return h.promise().value; }
};
Task f() {
  try {
    co_await just_stopped();
  } catch (...) {
    co_return 1;
  }
  co_return 2;
}
int main() {
  auto t = f();
  return t.h.done() ? 3 : t.result();
}
