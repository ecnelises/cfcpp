/* cf-test
purpose = "Deduce an array lvalue reference and a default byte allocator."
clauses = ["range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  int x[] = {42};
  auto e = std::ranges::elements_of(x);
  static_assert(std::same_as<decltype(e), std::ranges::elements_of<int(&)[1]>>);
  return e.range[0];
}
