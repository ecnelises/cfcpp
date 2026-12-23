/* cf-test
purpose = "Reject partial overlap between live frames sharing an allocation."
clauses = ["dcl.fct.def.coroutine","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <coroutine>
#include <new>
alignas(16) unsigned char storage[2048];
int offset = 0;
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;
    void *operator new(std::size_t n) {
      if (n > 1024)
        throw std::bad_alloc{};
      return storage + offset;
    }
    void operator delete(void *, std::size_t) noexcept {}
    Task get_return_object() { return Task{H::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { result = v; }
    void unhandled_exception() { result = -1; }
  };
};
Task go() { co_return 42; } // cf-fail
int main() {
  auto a = go();
  offset = 16;
  auto b = go();
  return 0;
}
