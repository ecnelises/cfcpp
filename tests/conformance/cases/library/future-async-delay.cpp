/* cf-test
purpose = "Defer the invocation of a function pointer until a value is requested."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int add(int a, int b) { return a + b; }
int main() {
  auto f = std::async(std::launch::deferred, add, 20, 22);
  return f.get();
}
