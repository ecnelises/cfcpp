/* cf-test
purpose = "Preserve reference parameters and results through task invocation."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <thread>
int main() {
  int n = 0;
  std::packaged_task<int &(int &)> task([](int &v) -> int & { return v; });
  auto result = task.get_future();
  task(n);
  result.get() = 42;
  return n;
}
