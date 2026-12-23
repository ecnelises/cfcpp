/* cf-test
purpose = "Return a scalar computed by get_return_object with a specialized promise."
clauses = ["dcl.fct.def.coroutine","coroutine.traits"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct P {
  int get_return_object() { return 42; }
  std::suspend_never initial_suspend() noexcept { return {}; }
  std::suspend_never final_suspend() noexcept { return {}; }
  void return_void() {}
  void unhandled_exception() {}
};
struct Tag {};
template <> struct std::coroutine_traits<int, Tag> {
  using promise_type = P;
};
int run(Tag) { co_return; }
int main() { return run({}); }
