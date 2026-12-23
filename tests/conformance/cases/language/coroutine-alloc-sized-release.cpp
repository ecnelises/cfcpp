/* cf-test
purpose = "Pass the original size to the sized promise deallocation function."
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
    void *operator new(std::size_t n, int &x) {
      used = x;
      nbytes = n;
      return std::malloc(n);
    }
    void operator delete(void *p, std::size_t n) {
      if (n == nbytes)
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

Task test(int x) { co_return x; }
int main() {
  auto t = test(42);
  t.h.resume();
  int n = t.h.promise().result;
  t.h.destroy();
  return n == 42 && used == 42 && released == 1 ? 42 : 1;
}
