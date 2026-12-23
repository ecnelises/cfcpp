/* cf-test
purpose = "Move a noncopyable by-value parameter into persistent storage."
clauses = ["dcl.fct.def.coroutine","expr.await"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct Move {
  int x;
  Move(int n) : x(n) {}
  Move(const Move &) = delete;
  Move(Move &&other) noexcept : x(other.x) { other.x = 0; }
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
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};

Task test(Move x) { co_return x.x; }
int main() {
  auto t = test(Move(42));
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n;
}
