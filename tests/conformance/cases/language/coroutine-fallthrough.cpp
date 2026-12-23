/* cf-test
purpose = "Treat falling off the function body as an empty co_return for a void promise."
clauses = ["dcl.fct.def.coroutine","stmt.return.coroutine"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct Generator {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    Generator get_return_object() { return Generator{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() { result = 42; }
    std::suspend_always yield_value(int v) {
      result = v;
      return {};
    }
    void unhandled_exception() { result = -1; }
  };
};

Generator test() { co_await std::suspend_never{}; }
int main() {
  auto t = test();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
