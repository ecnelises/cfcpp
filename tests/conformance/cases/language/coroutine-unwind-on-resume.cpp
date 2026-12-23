/* cf-test
purpose = "Catch an exception from await_resume at the original suspension context."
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
struct A {
  bool await_ready() { return false; }
  void await_suspend(std::coroutine_handle<> h) noexcept {}
  int await_resume() { throw 42; }
};

Task test() {
  try {
    co_await A{};
  } catch (int x) {
    co_return x;
  }
  co_return 1;
}
int main() {
  auto t = test();
  t.h.resume();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
