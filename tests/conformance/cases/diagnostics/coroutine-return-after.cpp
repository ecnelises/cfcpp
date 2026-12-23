/* cf-test
purpose = "Reject an ordinary return following an await expression."
clauses = ["dcl.fct.def.coroutine","stmt.return.coroutine"]
mode = "diagnose"
code = "E.coroutine.return"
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
Task foo() {
  co_await std::suspend_never{};
  return {}; // cf-fail
}
