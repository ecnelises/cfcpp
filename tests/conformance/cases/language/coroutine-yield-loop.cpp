/* cf-test
purpose = "Resume a generator repeatedly at the same yield expression in a loop."
clauses = ["dcl.fct.def.coroutine","expr.yield"]
mode = "run"
result = 42
hosted = true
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
Generator seq(int n) {
  for (int i = 1; i <= n; ++i)
    co_yield i * 2;
}
int main() {
  auto g = seq(6);
  int sum = 0;
  while (!g.h.done()) {
    g.h.resume();
    if (!g.h.done())
      sum += g.h.promise().result;
  }
  g.h.destroy();
  return sum;
}
