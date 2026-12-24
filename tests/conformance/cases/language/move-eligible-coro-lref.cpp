/* cf-test
purpose = "Preserve a coroutine parameter declared as an lvalue reference."
clauses = ["expr.prim.id.unqual", "stmt.return.coroutine"]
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
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int &i) { result = i; }
    void return_value(int &&) { result = 1; }
    void unhandled_exception() { result = -1; }
  };
};
Task answer(int &i) { co_return i; }
int main() {
  int input = 42;
  auto t = answer(input);
  int n = t.h.done() ? t.h.promise().result : 1;
  t.h.destroy();
  return n;
}
