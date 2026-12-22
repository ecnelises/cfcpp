/* cf-test
purpose = "Ordinary operands and nested bind expressions can be composed with transparent function objects"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
int main() {
  auto f = std::bind(std::plus<>{}, _3, std::bind(std::multiplies<>{}, _1, _2));
  return f(6, 6, 6);
}
