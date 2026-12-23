/* cf-test
purpose = "Construct the promise with a reference to the coroutine parameter copy."
clauses = ["dcl.fct.def.coroutine","coroutine.traits"]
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
    promise_type(int &x) : result(x) { x += 1; }
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};

Task test(int i) { co_return 2 * i; }
int main() {
  auto t = test(20);
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
