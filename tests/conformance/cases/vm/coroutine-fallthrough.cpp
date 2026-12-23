/* cf-test
purpose = "Detect falling off the body with no return_void member."
clauses = ["coroutine.handle","dcl.fct.def.coroutine"]
mode = "vm-ub"
code = "E.vm.ub.missing-return"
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
Task test() { co_await std::suspend_never{}; } // cf-fail
int main() {
  auto t = test();
  t.h();
}
