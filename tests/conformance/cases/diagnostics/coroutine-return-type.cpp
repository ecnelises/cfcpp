/* cf-test
purpose = "Require the promise return operation to return void."
clauses = ["dcl.fct.def.coroutine","stmt.return.coroutine"]
mode = "diagnose"
code = "E.coroutine.protocol"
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
    int return_value(int v) { return v; }
    void unhandled_exception() { result = -1; }
  };
};
Task foo() { co_return 42; } // cf-fail
