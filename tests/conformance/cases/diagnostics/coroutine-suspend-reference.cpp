/* cf-test
purpose = "Require a prvalue result from await_suspend."
clauses = ["dcl.fct.def.coroutine","expr.await"]
mode = "diagnose"
code = "E.coroutine.suspend"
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
  bool &await_suspend(std::coroutine_handle<> h) noexcept {
    static bool b;
    return b;
  }
  int await_resume() { return 2; }
};
Task foo() { co_return co_await A{}; } // cf-fail
