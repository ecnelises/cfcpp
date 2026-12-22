/* cf-test
purpose = "The stored callable remains an lvalue even in an rvalue binder"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
struct F {
  int v = 0;
  constexpr int operator()(int x) { return v += x; }
};
int main() {
  auto f = std::bind(F{}, _1);
  f(40);
  return std::move(f)(2);
}
