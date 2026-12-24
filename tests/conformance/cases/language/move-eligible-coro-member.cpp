/* cf-test
purpose = "Pass a member subobject to return_value as an lvalue."
clauses = ["expr.prim.id.unqual", "stmt.return.coroutine"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct X {
  int n;
  X(int i = 42) : n(i) {}
  X(const X &) : n(1) {}
  X(X &&x) : n(x.n) { x.n = 2; }
};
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
Task answer() {
  X a;
  co_return a.n;
}
int main() {
  auto t = answer();
  int n = t.h.done() ? t.h.promise().result : 1;
  t.h.destroy();
  return n;
}
