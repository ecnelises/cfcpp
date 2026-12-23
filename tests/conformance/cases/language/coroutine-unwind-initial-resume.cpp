/* cf-test
purpose = "Send exceptions from the initial await_resume to unhandled_exception."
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
    struct A {
      bool await_ready() { return false; }
      void await_suspend(H) {}
      void await_resume() { throw 42; }
    };
    A initial_suspend() { return {}; }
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

Task test() { co_return 1; }
int main() {
  auto t = test();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
