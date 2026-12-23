/* cf-test
purpose = "A single notification releases every worker waiting on the same boolean."
clauses = ["atomics.wait", "atomics.types.operations"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <thread>
int main() {
  std::atomic<int> arrived = 0, ended = 0;
  std::atomic<bool> run = false;
  std::thread workers[6];
  for (auto &t : workers)
    t = std::thread([&] {
      ++arrived;
      arrived.notify_one();
      run.wait(false);
      ++ended;
    });
  while (true) {
    int n = arrived.load();
    if (n == 6)
      break;
    arrived.wait(n);
  }
  run.store(true);
  run.notify_all();
  for (auto &t : workers)
    t.join();
  return ended.load() == 6 ? 42 : 1;
}
