/* cf-test
purpose = "Use dims as an all-dynamic shape with the specified integer type."
clauses = ["mdspan.extents.dims", "mdspan.extents.dextents"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
#include <type_traits>
static_assert(std::is_same_v<std::dims<0>, std::extents<std::size_t>>);
static_assert(std::is_same_v<std::dims<3, int>, std::dextents<int, 3>>);
int main() {
  std::dims<3, int> e(2, 3, 7);
  return std::layout_left::mapping(e).required_span_size();
}
