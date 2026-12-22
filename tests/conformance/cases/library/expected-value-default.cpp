/* cf-test
purpose = "The defaulted fallback type for value_or allows deduction from an untyped braced list in C++26."
clauses = ["expected.object.obs"]
mode = "diagnose"
years = [23,26]
[cxx23]
code = "E.overload.none"
[cxx26]
mode = "run"
result = 42
hosted = true
*/
#include <expected>
struct Answer {
  int first;
  int second;
};
int main() {
  std::expected<Answer, int> x(std::unexpect, 7);
  auto a = x.value_or({40, 2}); // cf-fail
  return a.first + a.second;
}
