/* cf-test
purpose = "Decay arrays and copy lvalues in the caller then invoke the stored functor as an rvalue."
clauses = ["thread.thread.constr", "thread.thread.this"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

struct Job {
  std::thread::id *copy;
  int value;
  Job(std::thread::id *p, int n) : copy(p), value(n) {}
  Job(const Job &j) : copy(j.copy), value(j.value) {
    *copy = std::this_thread::get_id();
  }
  void operator()(int *p) && { p[0] += value; }
};
int main() {
  std::thread::id copy;
  int a[2] = {7, 17};
  Job job(&copy, 35);
  std::thread t(job, a);
  job.value = 0;
  t.join();
  return copy == std::this_thread::get_id() && a[1] == 17 ? a[0] : 1;
}
