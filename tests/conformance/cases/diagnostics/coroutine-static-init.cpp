/* cf-test
purpose = "Reject suspension in the initializer of a static local."
clauses = ["dcl.fct.def.coroutine","expr.await"]
mode = "diagnose"
code = "E.coroutine.context"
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
  void await_suspend(std::coroutine_handle<> h) noexcept {}
  int await_resume() { return 2; }
};
Task foo() {
  static int x = co_await A{}; // cf-fail
  co_return x;
}
