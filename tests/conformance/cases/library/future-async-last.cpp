/* cf-test
purpose = "Release the last shared reader and synchronize with the asynchronous worker."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <thread>
int main() {
  int n = 0;
  auto f = std::async(std::launch::async, [&] { n = 42; }).share();
  auto copy = f;
  f = std::shared_future<void>{};
  copy = std::shared_future<void>{};
  return n;
}
