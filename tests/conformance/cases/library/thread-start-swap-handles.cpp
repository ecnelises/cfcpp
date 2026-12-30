/* cf-test
purpose = "Swapping thread handles leaves each job with its own state."
clauses = ["thread.thread.constr"]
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
  int d = 0, e = 0, x = 0, y = 0;
  std::thread t(Job(&d, &x), 20);
  std::thread u(Job(&e, &y), 20);
  t.swap(u);
  t.join();
  u.join();
  return d == 1 && e == 1 ? x + y + d + e : 0;
}
