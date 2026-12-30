/* cf-test
purpose = "Repeat creation and joining while reusing the result storage."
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
  int d = 0, x = 0;
  for (int i = 0; i < 7; ++i) {
    std::thread t(Job(&d, &x), i + 29);
    t.join();
    if (d != i + 1)
      return 0;
  }
  return x + d;
}
