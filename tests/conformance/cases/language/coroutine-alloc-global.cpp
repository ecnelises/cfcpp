/* cf-test
purpose = "Look up allocation and deallocation globally when the promise supplies neither."
clauses = ["dcl.fct.def.coroutine"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
#include <cstdlib>
int used = 0, released = 0;
std::size_t nbytes = 0;
void *operator new(std::size_t n) {
  ++used;
  return std::malloc(n);
}
void operator delete(void *p) noexcept {
  ++released;
  std::free(p);
}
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
  t.h();
  int n = t.h.promise().result;
  t.h.destroy();
  return used == 1 && released == 1 ? n : 1;
}
