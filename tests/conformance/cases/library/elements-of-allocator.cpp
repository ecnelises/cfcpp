/* cf-test
purpose = "Deduce an explicit allocator and store its state."
clauses = ["range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
struct Alloc {
  int i;
};
int main() {
  int x[] = {12};
  auto e = std::ranges::elements_of(x, Alloc{30});
  static_assert(
      std::same_as<decltype(e), std::ranges::elements_of<int(&)[1], Alloc>>);
  return e.range[0] + e.allocator.i;
}
