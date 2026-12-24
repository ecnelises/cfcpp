/* cf-test
purpose = "Transfer a move-only argument and a move-only result."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <memory>
int main() {
  auto f = std::async(
      std::launch::async, [](std::unique_ptr<int> x) { return x; },
      std::make_unique<int>(42));
  return *f.get();
}
