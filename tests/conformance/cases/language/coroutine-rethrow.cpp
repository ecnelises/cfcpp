/* cf-test
purpose = "Rethrow from unhandled_exception and inspect the active exception object."
clauses = ["dcl.fct.def.coroutine","except.throw"]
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
    void unhandled_exception() {
      try {
        throw;
      } catch (int e) {
        result = e;
      }
    }
  };
};

Task test() {
  throw 42;
  co_return 1;
}
int main() {
  auto t = test();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
