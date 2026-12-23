/* cf-test
purpose = "A detached worker can observe a later request from another owner of the same state."
clauses = ["thread.jthread.mem", "thread.jthread.stop"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <thread>
std::atomic<int> result = 0;
int main() {
  std::stop_source source(std::nostopstate);
  {
    std::jthread a([](std::stop_token t) {
      while (!t.stop_requested())
        std::this_thread::yield();
      result = 42;
    });
    source = a.get_stop_source();
    a.detach();
    if (a.joinable())
      return 1;
  }
  if (!source.request_stop())
    return 2;
  while (!result.load())
    std::this_thread::yield();
  return result.load();
}
