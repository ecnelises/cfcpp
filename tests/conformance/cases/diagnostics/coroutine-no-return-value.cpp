/* cf-test
purpose = "Require return_value for a nonvoid co_return operand."
clauses = ["dcl.fct.def.coroutine","stmt.return.coroutine"]
mode = "diagnose"
code = "E.lookup.member"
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
Generator foo() { co_return 1; } // cf-fail
