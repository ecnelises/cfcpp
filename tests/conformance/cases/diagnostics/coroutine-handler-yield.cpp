/* cf-test
purpose = "Reject a yield expression in a handler."
clauses = ["dcl.fct.def.coroutine","expr.yield"]
mode = "diagnose"
code = "E.coroutine.context"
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
    void return_void() {}
    std::suspend_always yield_value(int v) {
      result = v;
      return {};
    }
    void unhandled_exception() { result = -1; }
  };
};
Generator foo() {
  try {
    throw 1;
  } catch (...) {
    co_yield 1; // cf-fail
  }
}
