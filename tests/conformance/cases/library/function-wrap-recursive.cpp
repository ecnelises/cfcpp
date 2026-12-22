/* cf-test
purpose = "A lambda can hold a reference to a wrapper and invoke it recursively"
clauses = ["func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  std::function<int(int)> fact;
  fact = [&](int n) { return n < 2 ? 1 : n * fact(n - 1); };
  return fact(4) + 18;
}
