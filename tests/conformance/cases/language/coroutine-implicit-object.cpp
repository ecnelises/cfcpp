/* cf-test
purpose = "Use the implicit object parameter in a suspended const member function."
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

struct S {
  int n;
  Task generate() const { co_return n; }
};
S s{42};
int main() {
  auto t = s.generate();
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
