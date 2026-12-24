/* cf-test
purpose = "Complete a result with no associated value."
clauses = ["futures.promise", "futures.unique.future"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  std::promise<void> p;
  auto f = p.get_future();
  p.set_value();
  f.get();
  return !f.valid() ? 42 : 0;
}
