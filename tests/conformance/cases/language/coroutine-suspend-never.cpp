/* cf-test
purpose = "Run through initial and explicit non-suspending awaitables before returning."
clauses = ["dcl.fct.def.coroutine","expr.await"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};
Task answer(int x) {
  co_await std::suspend_never{};
  co_return x;
}
int main() {
  auto t = answer(42);
  int n = t.h.done() ? t.h.promise().result : 1;
  t.h.destroy();
  return n;
}
