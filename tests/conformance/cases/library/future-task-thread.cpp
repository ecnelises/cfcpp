/* cf-test
purpose = "Move a packaged task into a new thread and wait for its result."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <thread>
int main() {
  std::packaged_task<int(int)> task([](int n) { return n * 2; });
  auto f = task.get_future();
  std::thread worker(std::move(task), 21);
  worker.join();
  return !task.valid() ? f.get() : 1;
}
