/* cf-test
purpose = "Retire the converted handle argument after synchronous frame destruction."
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
  void await_suspend(std::coroutine_handle<> h) {
    h.destroy();
    state += 2;
  }
  void await_resume() { state += 50; }
};
struct Guard {
  ~Guard() { state += 40; }
};
Task test() {
  Guard g;
  co_await A{};
  co_return 1;
}
int main() {
  auto t = test();
  t.h();
  return state;
}
