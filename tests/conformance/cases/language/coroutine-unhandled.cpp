/* cf-test
purpose = "Call unhandled_exception before reaching the final suspension."
clauses = ["dcl.fct.def.coroutine","except.handle"]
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
Task error() {
  throw 42;
  co_return 1;
}
int main() {
  auto t = error();
  t.h();
  int n = t.h.done() && t.h.promise().result == -1 ? 42 : 1;
  t.h.destroy();
  return n;
}
