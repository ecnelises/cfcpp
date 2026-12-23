/* cf-test
purpose = "Pass a braced initializer to the promise return_value operation."
clauses = ["dcl.fct.def.coroutine","stmt.return.coroutine"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct Pair {
  int i;
  int j;
};
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(Pair v) { result = v.i + v.j; }
    void unhandled_exception() { result = -1; }
  };
};

Task test() { co_return {20, 22}; }
int main() {
  auto t = test();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
