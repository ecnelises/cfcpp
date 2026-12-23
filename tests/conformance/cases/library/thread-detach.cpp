/* cf-test
purpose = "Detach releases join rights while the worker can continue to make progress."
clauses = ["thread.thread.member", "thread.thread.this"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

#include <atomic>
std::atomic<int> status(0);
void start() {
  while (status.load() == 0)
    std::this_thread::yield();
  status.store(42);
}
int main() {
  std::thread a(start);
  a.detach();
  if (a.get_id() != std::thread::id() || a.joinable())
    return 1;
  status = 1;
  while (status.load() == 1)
    std::this_thread::yield();
  return status.load();
}
