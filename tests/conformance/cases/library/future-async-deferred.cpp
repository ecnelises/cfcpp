/* cf-test
purpose = "Leave deferred work untouched by timed waits and run it once in the waiting thread."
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
  int calls = 0;
  auto me = std::this_thread::get_id();
  auto s = std::async(std::launch::deferred, [&] {
             ++calls;
             return std::this_thread::get_id() == me ? 42 : 0;
           }).share();
  auto a = s;
  if (s.wait_for(0ns) != std::future_status::deferred ||
      a.wait_until(std::chrono::steady_clock::now()) !=
          std::future_status::deferred ||
      calls != 0)
    return 1;
  a.wait();
  s.wait();
  return calls == 1 && a.get() == s.get() &&
                 a.wait_for(0ms) == std::future_status::ready
             ? a.get()
             : 1;
}
