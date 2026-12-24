/* cf-test
purpose = "Resume a connected awaiter on a different thread"
clauses = ["exec.connect", "expr.await"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <coroutine>
#include <exception>
#include <execution>
#include <thread>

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
  void set_value(int n) && noexcept { *value = n; }
  void set_stopped() && noexcept { *value = -1; }
  void set_error(std::exception_ptr) && noexcept { *value = -2; }
};
int main() {
  int n = 0;
  std::coroutine_handle<> h;
  auto op = connect(Deferred{&h}, Receiver{&n});
  start(op);
  std::thread worker([h] { h.resume(); });
  worker.join();
  return n;
}
