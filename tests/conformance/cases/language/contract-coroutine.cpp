/* cf-test
purpose = "Run the entry and exit sequences once at the call, independently of resumption."
clauses = ["dcl.contract.func", "expr.call", "expr.await", "dcl.fct.def.coroutine"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <coroutine>
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}
  };
};
int list;
bool mark(int n) {
  list = list * 10 + n;
  return true;
}
Task f(int &n) pre(n == 41 && mark(1)) post(r : n == 41 && r.h && mark(2)) {
  mark(3);
  ++n;
  co_return;
}
int main() {
  int n = 41;
  auto t = f(n);
  if (list != 12)
    return 1;
  t.h.resume();
  t.h.destroy();
  return list == 123 ? n : 2;
}
