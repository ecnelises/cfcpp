/* cf-test
purpose = "Destroy the suspended frame from the completion handler"
clauses = ["exec.connect", "expr.await"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <coroutine>
#include <exception>
#include <execution>
#include <new>

namespace ex = std::execution;
using namespace ex;
struct Deferred {
  std::coroutine_handle<> *out;
  bool await_ready() const noexcept { return false; }
  void await_suspend(std::coroutine_handle<> h) noexcept { *out = h; }
  int await_resume() { return 42; }
};
struct Receiver {
  using receiver_concept = receiver_tag;
  int *value;
  void *owner;
  void (*remove)(void *);
  void set_value(int n) && noexcept {
    *value = n;
    remove(owner);
  }
  void set_stopped() && noexcept { *value = -1; }
  void set_error(std::exception_ptr) && noexcept { *value = -2; }
};
int main() {
  int n = 0;
  std::coroutine_handle<> h;
  using Op = connect_result_t<Deferred, Receiver>;
  alignas(Op) unsigned char data[sizeof(Op)];
  auto op = ::new (data)
      Op(connect(Deferred{&h}, Receiver{&n, data, [](void *p) {
                                          static_cast<Op *>(p)->~Op();
                                        }}));
  start(*op);
  h.resume();
  return n;
}
