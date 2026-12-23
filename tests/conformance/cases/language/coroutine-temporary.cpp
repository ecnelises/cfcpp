/* cf-test
purpose = "Extend a temporary through a full-expression containing an await."
clauses = ["dcl.fct.def.coroutine","class.temporary"]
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
int alive = 0;
struct X {
  X() { ++alive; }
  ~X() { --alive; }
  int get() { return alive; }
};
struct A {
  bool await_ready() { return false; }
  void await_suspend(std::coroutine_handle<> h) noexcept {}
  int await_resume() { return 2; }
};

Task test() {
  int n = (X{}, co_await A{});
  co_return alive + n + 40;
}
int main() {
  auto t = test();
  t.h.resume();
  if (alive != 1)
    return 1;
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
