/* cf-test
purpose = "Release an unobserved deferred state without running its function."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  int n = 42;
  {
    auto f = std::async(std::launch::deferred, [&] { n = 0; });
  }
  return n;
}
