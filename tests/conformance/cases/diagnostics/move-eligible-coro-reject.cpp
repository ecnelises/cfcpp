/* cf-test
purpose = "Do not retry an ineligible lvalue overload for a C++23 promise."
clauses = ["expr.prim.id.unqual", "stmt.return.coroutine"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
*/
#include <coroutine>

struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int &i) { result = i; }
    void unhandled_exception() { result = -1; }
  };
};
Task answer(int i) { co_return i; } // cf-fail
int main() {
  auto t = answer(42);
  int n = t.h.done() ? t.h.promise().result : 1;
  t.h.destroy();
  return n;
}
