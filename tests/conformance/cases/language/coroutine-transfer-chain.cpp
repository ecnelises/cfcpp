/* cf-test
purpose = "Transfer through 640 suspended frames with a single original resumer."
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
struct Jump {
  std::coroutine_handle<> target;
  bool await_ready() const noexcept { return false; }
  std::coroutine_handle<>
  await_suspend(std::coroutine_handle<>) const noexcept {
    return target;
  }
  void await_resume() const noexcept {}
};
int count = 0;
Task link(Task::H next) {
  ++count;
  if (next)
    co_await Jump{next};
  co_return 42;
}
int main() {
  Task list[640]{};
  Task::H prev{};
  for (int i = 0; i < 640; ++i) {
    list[i] = link(prev);
    prev = list[i].h;
  }
  prev.resume();
  int result =
      list[0].h.done() && count == 640 ? list[0].h.promise().result : 1;
  for (int i = 639; i >= 0; --i)
    list[i].h.destroy();
  return result;
}
