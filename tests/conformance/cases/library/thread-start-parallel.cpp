/* cf-test
purpose = "Assign several live jobs to handles and join each one before examining its state."
clauses = ["thread.thread.constr", "thread.thread.assign"]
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
  int d[3] = {}, x[3] = {};
  std::thread t[3];
  for (int i = 0; i < 3; ++i)
    t[i] = std::thread(Job(&d[i], &x[i]), 12 + i);
  for (auto &u : t)
    u.join();
  int n = 0;
  for (int i = 0; i < 3; ++i) {
    if (d[i] != 1)
      return 0;
    n += d[i] + x[i];
  }
  return n;
}
