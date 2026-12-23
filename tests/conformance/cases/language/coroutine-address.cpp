/* cf-test
purpose = "Export and import a typed handle while retaining the same promise object."
clauses = ["dcl.fct.def.coroutine","coroutine.handle.export.import"]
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

Task test() { co_return 42; }
int main() {
  auto t = test();
  auto h = Task::H::from_address(t.h.address());
  if (h != t.h || &h.promise() != &t.h.promise())
    return 1;
  h();
  int n = h.promise().result;
  h.destroy();
  return n;
}
