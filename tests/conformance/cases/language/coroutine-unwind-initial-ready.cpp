/* cf-test
purpose = "Propagate initial readiness failure without entering the body handler."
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
      bool await_ready() { throw 41; }
      void await_suspend(H) {}
      void await_resume() {}
    };
    A initial_suspend() { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};
Task test() { co_return 0; }
int main() {
  try {
    auto t = test();
    return 1;
  } catch (int e) {
    return e + destroyed;
  }
}
