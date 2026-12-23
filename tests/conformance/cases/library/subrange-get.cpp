/* cf-test
purpose = "Access const endpoints through std and ranges get"
clauses = ["range.subrange.access"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
using S = r::subrange<int *>;
static_assert(std::tuple_size_v<S> == 2);
static_assert(std::is_same_v<std::tuple_element_t<0, const S>, int *>);
int main() {
  int a[]{40, 2};
  const S s(a, a + 2);
  return *std::get<0>(s) + *(r::get<1>(s) - 1);
}
