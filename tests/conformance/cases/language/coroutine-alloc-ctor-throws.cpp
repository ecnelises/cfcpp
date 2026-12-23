/* cf-test
purpose = "Release frame storage when the promise constructor exits via an exception."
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
    void *operator new(std::size_t n) {
      ++used;
      return std::malloc(n);
    }
    void operator delete(void *p) noexcept {
      ++released;
      std::free(p);
    }
    promise_type() { throw 40; }
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};

Task test() { co_return 1; }
int main() {
  try {
    auto t = test();
    return 1;
  } catch (int e) {
    return e + used + released;
  }
}
