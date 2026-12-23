/* cf-test
purpose = "Invalidate a pointer into a destroyed promise."
clauses = ["coroutine.handle","dcl.fct.def.coroutine"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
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
Task test() { co_return 42; }
int main() {
  auto t = test();
  int *p = &t.h.promise().result;
  t.h.destroy();
  return *p; // cf-fail
}
