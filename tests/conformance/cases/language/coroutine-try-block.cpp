/* cf-test
purpose = "Keep a catch handler active when suspending inside a try block."
clauses = ["dcl.fct.def.coroutine","except.handle"]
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

Task test() {
  try {
    co_await std::suspend_always{};
    throw 42;
  } catch (int n) {
    co_return n;
  }
}
int main() {
  auto t = test();
  t.h.resume();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
