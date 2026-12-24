/* cf-test
purpose = "Deduce a packaged task signature from a closure."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int add(int x) { return x + 2; }
int main() {
  std::packaged_task task([](int v) { return v + 2; });
  auto f = task.get_future();
  task(40);
  return f.get();
}
