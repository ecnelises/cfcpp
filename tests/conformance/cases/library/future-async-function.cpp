/* cf-test
purpose = "Invoke a function pointer asynchronously with two decay-copied arguments."
clauses = ["futures.async", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int add(int a, int b) { return a + b; }
int main() {
  auto f = std::async(std::launch::async, add, 20, 22);
  return f.get();
}
