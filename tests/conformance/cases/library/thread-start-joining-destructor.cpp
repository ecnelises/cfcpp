/* cf-test
purpose = "Leave scope with a joinable jthread and verify destruction after joining."
clauses = ["thread.thread.constr", "thread.jthread.cons"]
mode = "run"
result = 42
hosted = true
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
  {
    std::jthread t(Job(&d, &x), 41);
  }
  return d == 1 ? x + d : 0;
}
