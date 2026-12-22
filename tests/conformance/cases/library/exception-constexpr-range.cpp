/* cf-test
purpose = "An array bounds check may throw a caught out_of_range in constant evaluation."
clauses = ["array.members","out.of.range","expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <array>
constexpr int test() {
  std::array<int, 2> x{20, 22};
  try {
    return x.at(2);
  } catch (const std::out_of_range &e) {
    return e.what() != nullptr ? x[0] + x[1] : 1;
  }
}
static_assert(test() == 42);
int main() { return test(); }
