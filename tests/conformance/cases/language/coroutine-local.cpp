/* cf-test
purpose = "Preserve a parameter and a local across an explicit suspension."
clauses = ["dcl.fct.def.coroutine","expr.await"]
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
Task add(int x) {
  int y = x + 1;
  co_await std::suspend_always{};
  co_return y + x + 1;
}
int main() {
  auto t = add(20);
  t.h();
  if (t.h.done())
    return 1;
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
