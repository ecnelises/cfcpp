/* cf-test
purpose = "Construct empty regular and packed vectors without reading an element."
clauses = ["vector.cons", "vector.bool", "iterator.operations"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>
constexpr bool empty() {
  int a[] = {42};
  auto end = a + 1;
  std::vector<int> v(end, end);
  std::vector<bool> bits(end, end);
  return v.empty() && bits.empty() && std::distance(a, end) == 1;
}
static_assert(empty());
int main() { return empty() ? 42 : 0; }
