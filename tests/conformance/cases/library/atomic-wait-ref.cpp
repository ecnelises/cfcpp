/* cf-test
purpose = "Distinct references to the same object participate in one wait and notify sequence."
clauses = ["atomics.wait", "atomics.ref.ops", "atomics.flag"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <chrono>
#include <thread>
int main() {
  int n = 0;
  std::atomic_ref<int> a(n);
  std::atomic_flag ready;
  std::thread t([&] {
    std::atomic_ref<int> b(n);
    ready.test_and_set();
    ready.notify_all();
    b.wait(0);
    b.fetch_add(2);
  });
  ready.wait(false);
  std::this_thread::sleep_for(std::chrono::microseconds(100));
  a.store(40);
  a.notify_one();
  t.join();
  return a.load();
}
