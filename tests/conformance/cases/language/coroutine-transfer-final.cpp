/* cf-test
purpose = "Transfer at final suspension and allow the successor to destroy the suspended frame."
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
std::coroutine_handle<> current = std::noop_coroutine();
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    Jump final_suspend() noexcept { return {current}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};

Task child() { co_return 40; }
Task parent(Task::H other) {
  co_await Jump{other};
  current = std::noop_coroutine();
  int val = other.promise().result;
  other.destroy();
  co_return val + 2;
}
int main() {
  auto a = child();
  auto b = parent(a.h);
  current = b.h;
  b.h.resume();
  int n = b.h.done() ? b.h.promise().result : 1;
  b.h.destroy();
  return n;
}
