/* cf-test
purpose = "Choose a const rvalue overload for an eligible const object."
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
    void return_value(const int &) { result = 1; }
    void return_value(const int &&i) { result = i; }
    void unhandled_exception() { result = -1; }
  };
};
Task answer() {
  const int i = 42;
  co_return i;
}
int main() {
  auto t = answer();
  int n = t.h.done() ? t.h.promise().result : 1;
  t.h.destroy();
  return n;
}
