/* cf-test
purpose = "A nested bind expression is evaluated on all unbound arguments"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
int add(int x, int y) { return x + y; }
int main() {
  auto g = std::bind(add, std::bind(add, _1, 20), _2);
  return g(1, 21);
}
