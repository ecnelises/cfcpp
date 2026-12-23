/* cf-test
purpose = "Check contiguous range requirements, reverse iterators and pointer identities."
clauses = ["inplace.vector.data"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
#include <ranges>
using V = std::inplace_vector<int, 4>;
static_assert(std::ranges::contiguous_range<V>);
static_assert(std::ranges::sized_range<const V>);
static_assert(std::ranges::common_range<V>);
static_assert(std::same_as<V::reference, int &>);
static_assert(V::capacity() == 4 && V::max_size() == 4);
int main() {
  V v{40, 2};
  return v.data() == &v.front() && v.data() + 1 == &v.back() &&
                 v.crbegin()[1] == 40
             ? 42
             : 1;
}
