/* cf-test
purpose = "Moving a handle preserves sole ownership of the running job."
clauses = ["thread.thread.constr", "thread.thread.member"]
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
  std::thread t(Job(&d, &x), 41);
  std::thread u(std::move(t));
  u.join();
  return d == 1 && !t.joinable() ? x + d : 0;
}
