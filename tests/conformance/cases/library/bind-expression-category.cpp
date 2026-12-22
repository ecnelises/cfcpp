/* cf-test
purpose = "Placeholder substitution preserves the category of the unbound argument"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
struct F {
  int operator()(int &) const { return 0; }
  int operator()(int &&) const { return 42; }
};
int main() {
  auto f = std::bind(F{}, _1);
  int x = 0;
  return f(x) + f(1);
}
