/* cf-test
purpose = "Recover the unsigned size type and data pointer of a vector"
clauses = ["range.prim.size","range.prim.data","range.refinements"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <vector>
using V = std::vector<int>;
static_assert(std::ranges::contiguous_range<V> && std::ranges::sized_range<V>);
static_assert(std::same_as<std::ranges::range_size_t<V>, std::size_t>);
int main() {
  V v{42};
  return std::ranges::data(v) == v.data() && std::ranges::size(v) == 1 &&
                 !std::ranges::empty(v)
             ? *std::ranges::begin(v)
             : 0;
}
