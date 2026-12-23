/* cf-test
purpose = "Pass the typed handle for the current promise into await_suspend."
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
int observed = 0;
struct B {
  bool await_ready() { return false; }
  void await_suspend(Task::H h) { observed = h.promise().result + 40; }
  int await_resume() { return 2; }
};
Task test() {
  int n = co_await B{};
  co_return observed + n;
}
int main() {
  auto t = test();
  t.h.resume();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
