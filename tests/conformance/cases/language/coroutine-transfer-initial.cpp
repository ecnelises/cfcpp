/* cf-test
purpose = "Follow the successor from an initial await before returning the result object."
clauses = ["dcl.fct.def.coroutine","expr.await"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct Jump {
  std::coroutine_handle<> target;
  bool await_ready() const noexcept { return false; }
  std::coroutine_handle<>
  await_suspend(std::coroutine_handle<>) const noexcept {
    return target;
  }
  void await_resume() const noexcept {}
};
std::coroutine_handle<> first;
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    Jump initial_suspend() noexcept {
      return {first ? first : std::noop_coroutine()};
    }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};
Task run(int i) { co_return i; }
int main() {
  auto a = run(42);
  first = a.h;
  auto b = run(2);
  int n = a.h.done() && !b.h.done() ? a.h.promise().result : 1;
  b.h.destroy();
  a.h.destroy();
  return n;
}
