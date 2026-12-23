/* cf-test
purpose = "Transfer to another coroutine after releasing the previous frame."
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
  Task::H next;
  bool await_ready() { return false; }
  Task::H await_suspend(Task::H h) {
    auto result = next;
    h.destroy();
    return result;
  }
  void await_resume() { state += 50; }
};
struct Guard {
  ~Guard() { state += 40; }
};
Task test(Task::H target) {
  Guard g;
  co_await A{target};
  co_return 1;
}
Task finish() { co_return state + 2; }
int main() {
  auto t = finish();
  test(t.h).h.resume();
  int x = t.h.promise().result;
  t.h.destroy();
  return x;
}
