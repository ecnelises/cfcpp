/* cf-test
purpose = "Store a return value in the task result."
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
  return f.get();
}
