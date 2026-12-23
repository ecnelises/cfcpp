/* cf-test
purpose = "Resume both an inner and an outer await used as one expression."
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
  int x;
  bool await_ready() const { return false; }
  void await_suspend(Task::H) const {}
  int await_resume() const { return x + 1; }
};
Task test() { co_return co_await A{co_await A{40}}; }
int main() {
  auto t = test();
  t.h.resume();
  t.h.resume();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
