/* cf-test
purpose = "Synchronize writes from an asynchronous callable with a void return type."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  int v = 0;
  auto f = std::async(std::launch::async, [&] { v = 42; });
  f.get();
  return v;
}
