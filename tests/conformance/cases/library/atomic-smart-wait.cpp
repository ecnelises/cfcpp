/* cf-test
purpose = "Wake a shared waiter after publishing a replacement and notify a weak waiter."
clauses = ["util.smartptr.atomic.shared", "util.smartptr.atomic.weak", "atomics.wait"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
int main() {
  auto p = std::make_shared<int>(16);
  auto q = std::make_shared<int>(26);
  std::atomic<std::shared_ptr<int>> cell(p);
  std::atomic<std::weak_ptr<int>> watch(q);
  int seen = 0;
  std::thread t([&] {
    cell.wait(p, std::memory_order_acquire);
    seen = *cell.load();
    watch.store(p, std::memory_order_release);
    watch.notify_all();
  });
  cell.store(q, std::memory_order_release);
  cell.notify_one();
  watch.wait(q);
  t.join();
  return seen + *watch.load().lock();
}
