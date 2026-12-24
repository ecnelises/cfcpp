/* cf-test
purpose = "Keep timed waits pending until thread-local destruction finishes."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <future>
#include <thread>
using namespace std::chrono_literals;
struct Final {
  std::promise<void> *begun;
  std::future<void> *gate;
  ~Final() {
    begun->set_value();
    gate->wait();
  }
};
int main() {
  std::promise<void> start, go;
  auto g = go.get_future();
  auto s = start.get_future();
  auto f = std::async(std::launch::async, [&] {
    static thread_local Final finalizer{&start, &g};
    (void)finalizer;
    return 42;
  });
  s.wait();
  bool pending = f.wait_for(0ms) == std::future_status::timeout;
  go.set_value();
  return pending ? f.get() : 0;
}
