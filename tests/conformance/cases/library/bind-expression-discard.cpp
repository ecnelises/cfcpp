/* cf-test
purpose = "An explicit void result type discards a non-void invocation result"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
int n = 0;
int set(int x) { return n = x; }
int main() {
  auto g = std::bind<void>(set, _2);
  g(17, 42);
  return n;
}
