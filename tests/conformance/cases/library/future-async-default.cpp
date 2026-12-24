/* cf-test
purpose = "Accept the default launch policy and retrieve its result."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int add(int a, int b) { return a + b; }
int main() {
  auto f = std::async(add, 20, 22);
  return f.get();
}
