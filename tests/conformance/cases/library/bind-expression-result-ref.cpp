/* cf-test
purpose = "An explicit lvalue reference result aliases the original argument"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
int &ref(int &n) { return n; }
int main() {
  auto f = std::bind<int &>(ref, _1);
  int n = 1;
  f(n) = 42;
  return n;
}
