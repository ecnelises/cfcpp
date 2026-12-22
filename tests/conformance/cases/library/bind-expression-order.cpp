/* cf-test
purpose = "Reordering two placeholders supplies arguments in the bound order"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
int f(int x, int y) { return x * 10 + y; }
int main() {
  auto g = std::bind(f, _2, _1);
  return g(2, 4);
}
