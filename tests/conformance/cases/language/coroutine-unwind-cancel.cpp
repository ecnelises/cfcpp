/* cf-test
purpose = "Destroy the active awaiter before destroying the promise during cancellation."
clauses = ["dcl.fct.def.coroutine","expr.await"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
int step = 0;
struct M {
  int k;
  ~M() { step = step * 10 + k; }
};
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    ~promise_type() { step = step * 10 + 2; }
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};
struct A {
  ~A() { step = step * 10 + 4; }
  bool await_ready() { return false; }
  void await_suspend(std::coroutine_handle<> h) noexcept {}
  int await_resume() { return 2; }
};

Task test() {
  co_await A{};
  co_return 1;
}
int main() {
  auto t = test();
  t.h.resume();
  t.h.destroy();
  return step;
}
