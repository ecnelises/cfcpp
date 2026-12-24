/* cf-test
purpose = "Join an asynchronous worker and rethrow its exception to concurrent shared readers."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <thread>
int main() {
  auto f = std::async(std::launch::async, []() -> int { throw 21; }).share();
  auto a = f;
  int n = 0;
  std::thread first([&] {
    try {
      a.get();
    } catch (int v) {
      n = v;
    }
  });
  int m = 0;
  try {
    f.get();
  } catch (int v) {
    m = v;
  }
  first.join();
  return m + n;
}
