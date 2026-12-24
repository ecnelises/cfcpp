/* cf-test
purpose = "Forward a promise environment query"
clauses = ["exec.as.awaitable", "exec.read.env"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <coroutine>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Q : std::forwarding_query_t {
  template <class E> auto operator()(const E &e) const noexcept {
    return e.query(*this);
  }
};
struct Task {
  struct promise_type : with_awaitable_senders<promise_type> {
    int value = 0;
    auto get_env() const noexcept { return prop{Q{}, 42}; }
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
Task f() { co_return co_await read_env(Q{}); }
int main() {
  auto t = f();
  return t.result();
}
