/* cf-test
purpose = "Suspend initially, store an integer result and destroy the completed frame."
clauses = ["dcl.fct.def.coroutine","coroutine.handle.resumption"]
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
Task answer() { co_return 42; }
int main() {
  auto t = answer();
  if (!t.h || t.h.done())
    return 1;
  t.h.resume();
  int n = t.h.done() ? t.h.promise().result : 2;
  t.h.destroy();
  return n;
}
