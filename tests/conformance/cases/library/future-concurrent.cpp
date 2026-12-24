/* cf-test
purpose = "Serialize competing setters and preserve the successful value."
clauses = ["futures.promise", "futures.unique.future", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <future>
#include <thread>
int main() {
  std::promise<int> p;
  auto f = p.get_future();
  std::atomic<int> winner(0), rejected(0);
  std::thread workers[3];
  for (int i = 0; i < 3; ++i)
    workers[i] = std::thread([&, i] {
      try {
        p.set_value(i + 40);
        winner.store(i + 40);
      } catch (const std::future_error &e) {
        if (e.code() == std::future_errc::promise_already_satisfied)
          ++rejected;
      }
    });
  int v = f.get();
  for (auto &worker : workers)
    worker.join();
  return v == winner.load() && rejected.load() == 2 ? 42 : 1;
}
