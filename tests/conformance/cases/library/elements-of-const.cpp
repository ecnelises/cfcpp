/* cf-test
purpose = "Deduce the const array element type without decaying."
clauses = ["range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  const int x[] = {42};
  std::ranges::elements_of e(x);
  static_assert(std::same_as<decltype(e.range), const int(&)[1]>);
  return e.range[0];
}
