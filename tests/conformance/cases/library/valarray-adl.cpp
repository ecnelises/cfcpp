/* cf-test
purpose = "Find scalar math by argument-dependent lookup on user-defined elements."
clauses = ["valarray.transcend", "basic.lookup.argdep"]
mode = "run"
result = 42
hosted = true
*/
#include <valarray>

namespace sample {
struct Number {
  int value;
};
Number sqrt(Number x) { return {x.value / 2}; }
Number pow(Number base, Number exponent) {
  return {base.value * exponent.value};
}
} // namespace sample

int main() {
  std::valarray<sample::Number> a{{14}, {28}};
  std::valarray<sample::Number> b = std::pow(std::sqrt(a), sample::Number{3});
  return b[0].value == 21 ? b[1].value : 1;
}
