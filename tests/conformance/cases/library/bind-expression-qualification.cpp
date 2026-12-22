/* cf-test
purpose = "Wrapper constness is applied to the callable and ordinary stored values"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
struct F {
  int operator()(int &v) { return v; }
  int operator()(const int &v) const { return v + 1; }
};
int main() {
  auto f = std::bind(F{}, 41);
  const auto g = f;
  return f() == 41 ? g() : 0;
}
