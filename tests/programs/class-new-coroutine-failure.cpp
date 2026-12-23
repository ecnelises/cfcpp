#include <new>
#include <cstdlib>
#include <coroutine>
int used = 0, released = 0;
std::size_t nbytes = 0;
void *operator new(std::size_t, const std::nothrow_t &) noexcept {
  ++used;
  return nullptr;
}
struct Task {
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  H h;
  struct promise_type {
    int result = 0;

    static Task get_return_object_on_allocation_failure() noexcept {
      return Task{nullptr};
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
