/* cf-test
purpose = "A void signature evaluates the call while discarding its result"
clauses = ["func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  int n = 1;
  std::function<void(int)> f = [&](int i) { return n = i; };
  f(42);
  return n;
}
