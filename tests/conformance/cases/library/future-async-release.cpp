/* cf-test
purpose = "Join through thread-local destruction on the last release of an async result."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <thread>
struct Final {
  int *n;
  ~Final() { *n += 2; }
};
int main() {
  int n = 0;
  {
    auto f = std::async(std::launch::async, [&] {
      static thread_local Final at_exit{&n};
      (void)at_exit;
      std::this_thread::yield();
      n = 40;
    });
  }
  return n;
}
