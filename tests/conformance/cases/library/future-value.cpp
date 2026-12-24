/* cf-test
purpose = "Consume the unique result and release the reference to its state."
clauses = ["futures.promise", "futures.unique.future"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  std::promise<int> p;
  auto f = p.get_future();
  p.set_value(42);
  int result = f.get();
  return !f.valid() ? result : 1;
}
