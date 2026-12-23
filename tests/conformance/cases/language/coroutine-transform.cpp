/* cf-test
purpose = "Transform an integer operand using a promise member."
clauses = ["dcl.fct.def.coroutine","expr.await"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct A {
  bool await_ready() { return false; }
  void await_suspend(std::coroutine_handle<> h) noexcept {}
  int await_resume() { return 2; }
};
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    A await_transform(int v) {
      result = v;
      return A{};
    }
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};

Task test() {
  int n = co_await 17;
  co_return 40 + n;
}
int main() {
  auto t = test();
  t.h.resume();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
