/* cf-test
purpose = "Directly initialize a local aggregate from the await-resume result."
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
struct Pair {
  int i, j;
};
struct A {
  bool await_ready() { return false; }
  void await_suspend(std::coroutine_handle<> h) noexcept {}
  Pair await_resume() { return {20, 22}; }
};

Task test() {
  auto v = co_await A{};
  co_return v.i + v.j;
}
int main() {
  auto t = test();
  t.h.resume();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
