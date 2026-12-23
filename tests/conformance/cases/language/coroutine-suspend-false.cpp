/* cf-test
purpose = "Continue immediately when a bool await_suspend returns false."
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
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};
struct A {
  bool await_ready() { return false; }
  bool await_suspend(Task::H h) {
    h.promise().result = 1;
    return false;
  }
  int await_resume() { return 2; }
};
Task answer() {
  int n = 40;
  co_return n + co_await A{};
}
int main() {
  auto t = answer();
  t.h.resume();
  int n = t.h.done() ? t.h.promise().result : 1;
  t.h.destroy();
  return n;
}
