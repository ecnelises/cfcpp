/* cf-test
purpose = "A coroutine drops top-level parameter qualifiers in the replacement body."
clauses = ["dcl.contract.func", "dcl.fct.def.coroutine"]
mode = "diagnose"
code = "E.contract.parameter"
years = [26]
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
Task f(const int n) post(n > 0) { // cf-fail
  mark(3);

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
