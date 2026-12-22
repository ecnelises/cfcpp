/* cf-test
purpose = "An explicit result type converts the invocation result"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
int id(int i) { return i; }
int main() {
  auto f = std::bind<long>(id, _1);
  static_assert(std::is_same_v<long, decltype(f(2))>);
  return f(42);
}
