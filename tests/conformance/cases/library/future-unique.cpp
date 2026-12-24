/* cf-test
purpose = "Move a unique pointer into and out of a shared state."
clauses = ["futures.promise", "futures.unique.future"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <memory>
int main() {
  std::promise<std::unique_ptr<int>> p;
  auto f = p.get_future();
  p.set_value(std::make_unique<int>(42));
  auto item = f.get();
  return *item;
}
