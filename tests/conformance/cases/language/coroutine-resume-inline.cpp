/* cf-test
purpose = "Resume to completion from inside a suspending call."
clauses = ["expr.await","coroutine.handle.resumption"]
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
int state;
struct A {
  bool await_ready() { return false; }
  void await_suspend(Task::H h) {
    h.resume();
    state += 2;
  }
  void await_resume() { state += 40; }
};
Task test() {
  co_await A{};
  co_return state;
}
int main() {
  auto t = test();
  t.h();
  int n = t.h.promise().result;
  t.h.destroy();
  return n == 40 ? state : 0;
}
