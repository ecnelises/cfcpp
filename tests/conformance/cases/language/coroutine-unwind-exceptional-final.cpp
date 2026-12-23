/* cf-test
purpose = "Suspend finally and propagate an exception thrown by unhandled_exception."
clauses = ["dcl.fct.def.coroutine","expr.await"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
int destroyed = 0;
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    ~promise_type() { ++destroyed; }
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { throw; }
  };
};
Task test() {
  throw 41;
  co_return 1;
}
int main() {
  auto t = test();
  try {
    t.h.resume();
    return 1;
  } catch (int e) {
    if (destroyed || !t.h.done())
      return 2;
    t.h.destroy();
    return e + destroyed;
  }
}
