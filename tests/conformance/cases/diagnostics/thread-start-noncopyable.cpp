/* cf-test
purpose = "Reject an lvalue of a move-only callable type."
clauses = ["thread.thread.constr"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <memory>
#include <thread>
#include <utility>
struct Job {
  int *flag;
  int *value;
  Job(int *f, int *v) : flag(f), value(v) {}
  Job(const Job &) = delete;
  Job(Job &&o) noexcept : flag(o.flag), value(o.value) { o.flag = nullptr; }
  ~Job() {
    if (flag)
      ++*flag;
  }
  void operator()(int n) && { *value = n; }
};
int main() {
  int d = 0, x = 0;
  Job f(&d, &x);
  std::thread t(f, 42); // cf-fail
  t.join();
  return x;
}
