/* cf-test
purpose = "Two separate notifications can wake two waiters without reusing an already signaled registration."
clauses = ["atomics.wait", "atomics.types.operations"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <thread>
int main() {
  std::atomic<int> ready = 0, n = 0;
  std::atomic<char> mark = 'a';
  auto worker = [&] {
    ++ready;
    ready.notify_one();
    std::atomic_wait_explicit(&mark, 'a', std::memory_order_acquire);
    ++n;
  };
  std::thread a(worker), b(worker);
  while (true) {
    auto x = ready.load();
    if (x == 2)
      break;
    ready.wait(x);
  }
  mark.store('b', std::memory_order_release);
  std::atomic_notify_one(&mark);
  std::atomic_notify_one(&mark);
  a.join();
  b.join();
  return n.load() == 2 ? 42 : 1;
}
