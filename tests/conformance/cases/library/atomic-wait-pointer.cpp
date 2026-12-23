/* cf-test
purpose = "A pointer wait publishes the pointee through a release store and acquire load."
clauses = ["atomics.wait", "atomics.types.pointer", "atomics.flag"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <thread>
int main() {
  std::atomic<int *> ptr(nullptr);
  int x = 0, n = 0;
  std::thread t([&] {
    ptr.wait(nullptr, std::memory_order_acquire);
    n = *ptr.load();
  });
  x = 42;
  ptr.store(&x, std::memory_order_release);
  ptr.notify_one();
  t.join();
  return n;
}
