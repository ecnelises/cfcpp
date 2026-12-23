/* cf-test
purpose = "Reject simultaneous declarations of return_void and return_value."
clauses = ["dcl.fct.def.coroutine"]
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
    void return_void() {}
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};
Task foo() { co_return 42; } // cf-fail
