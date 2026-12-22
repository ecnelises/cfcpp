/* cf-test
purpose = "The checked observer may throw into a handler in the same constant evaluation starting in C++26."
clauses = ["expr.const","expected.object.obs","expected.bad"]
mode = "diagnose"
years = [23,26]
[cxx23]
code = "E.constexpr"
[cxx26]
mode = "run"
hosted = true
result = 42
*/
#include <expected>
constexpr int f() {
  try {
    std::expected<int, int> x(std::unexpect, 42);
    return x.value();
  } catch (const std::bad_expected_access<int> &e) {
    return e.error();
  }
}
static_assert(f() == 42); // cf-fail
int main() { return f(); }
