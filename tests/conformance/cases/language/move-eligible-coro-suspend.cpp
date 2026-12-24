/* cf-test
purpose = "Keep move eligibility after a non-suspending await."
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
    void return_value(int &) { result = 1; }
    void return_value(int &&i) { result = i; }
    void unhandled_exception() { result = -1; }
  };
};
Task answer(int i) {
  co_await std::suspend_never{};
  co_return i;
}
int main() {
  auto t = answer(42);
  int n = t.h.done() ? t.h.promise().result : 1;
  t.h.destroy();
  return n;
}
