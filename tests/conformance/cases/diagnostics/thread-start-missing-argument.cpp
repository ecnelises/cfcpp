/* cf-test
purpose = "Reject a callable that cannot be invoked with the stored arguments."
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
  std::thread t(Job(&d, &x)); // cf-fail
  t.join();
  return x;
}
