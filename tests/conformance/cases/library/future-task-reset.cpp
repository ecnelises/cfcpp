/* cf-test
purpose = "Reset a completed task and retain both results."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int add(int x) { return x + 2; }
int main() {
  std::packaged_task<int(int)> task(add);
  auto f = task.get_future();
  task(40);
  task.reset();
  auto g = task.get_future();
  task(10);
  return g.get() == 12 ? f.get() : 0;
}
