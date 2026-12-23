/* cf-test
purpose = "An integer handoff observes each change even when it precedes the actual sleep."
clauses = ["atomics.wait", "atomics.types.operations"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <thread>
int main() {
  std::atomic<int> x = 0;
  std::thread a([&] {
    x.wait(0);
    x.store(42);
    x.notify_one();
  });
  std::this_thread::sleep_for(std::chrono::microseconds(25));
  x.store(1);
  x.notify_all();
  x.wait(1);
  a.join();
  return x.load();
}
