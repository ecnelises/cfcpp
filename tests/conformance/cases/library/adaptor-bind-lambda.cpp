/* cf-test
purpose = "A lambda call target accepts a stored prefix argument"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
int main() {
  auto f = std::bind_front([](int x, int y) { return x + y; }, 40);
  return f(2);
}
