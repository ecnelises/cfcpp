/* cf-test
purpose = "Time out on an empty state and wait for a worker to deliver the result."
clauses = ["futures.promise", "futures.unique.future"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <future>
#include <thread>
using namespace std::chrono_literals;
int main() {
  std::promise<int> p;
  auto f = p.get_future();
  if (f.wait_for(0ms) != std::future_status::timeout)
    return 0;
  std::thread t([&] { p.set_value(42); });
  auto status = f.wait_until(std::chrono::steady_clock::now() + 10s);
  int k = f.get();
  t.join();
  return status == std::future_status::ready ? k : 1;
}
