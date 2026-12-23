/* cf-test
purpose = "Use a lambda with an explicit coroutine result type."
clauses = ["dcl.fct.def.coroutine","expr.prim.lambda"]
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
int main() {
  auto f = [](int i) -> Task { co_return i; };
  auto t = f(42);
  t.h();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
