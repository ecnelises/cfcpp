/* cf-test
purpose = "Accept a void coroutine via a program-defined coroutine_traits specialization."
clauses = ["dcl.fct.def.coroutine","coroutine.traits"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
int value = 0;
struct P {
  void get_return_object() {}
  std::suspend_never initial_suspend() noexcept { return {}; }
  std::suspend_never final_suspend() noexcept { return {}; }
  void return_void() { value = 42; }
  void unhandled_exception() { value = 1; }
};
struct Tag {};
template <> struct std::coroutine_traits<void, Tag> {
  using promise_type = P;
};
void run(Tag) { co_return; }
int main() {
  run({});
  return value;
}
