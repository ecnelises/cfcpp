/* cf-test
purpose = "Return the allocation-failure result without constructing or executing the coroutine."
clauses = ["dcl.fct.def.coroutine"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
#include <cstdlib>
int used = 0, released = 0;
std::size_t nbytes = 0;
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    void *operator new(std::size_t n) noexcept {
      ++used;
      return nullptr;
    }
    static Task get_return_object_on_allocation_failure() noexcept {
      return Task{nullptr};
    }
    void operator delete(void *p) noexcept {
      ++released;
      std::free(p);
    }
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};
Task f() {
  ++released;
  co_return 42;
}
int main() {
  Task x = f();
  return !x.h && used == 1 && released == 0 ? 42 : 1;
}
