/* cf-test
purpose = "Destroy inner and outer locals before entering the final suspension."
clauses = ["dcl.fct.def.coroutine","stmt.return.coroutine"]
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
int trace = 0;
struct Mark {
  int n;
  ~Mark() { trace = trace * 10 + n; }
};
Task test() {
  Mark a{2};
  {
    Mark b{4};
    co_return 3;
  }
}
int main() {
  auto t = test();
  t.h.resume();
  if (trace != 42 || t.h.promise().result != 3)
    return 1;
  t.h.destroy();
  return trace;
}
