/* cf-test
purpose = "A timed wait sees a running deferred invocation as pending."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <future>
#include <thread>
using namespace std::chrono_literals;
int main() {
  std::promise<void> entered, release;
  auto started = entered.get_future();
  auto gate = release.get_future();
  auto s = std::async(std::launch::deferred, [&] {
             entered.set_value();
             gate.wait();
             return 42;
           }).share();
  int n = 0;
  std::thread first([&] { n = s.get(); });
  started.wait();
  bool timed = s.wait_for(0ns) == std::future_status::timeout;
  release.set_value();
  int v = s.get();
  first.join();
  return timed && n == v ? n : 1;
}
