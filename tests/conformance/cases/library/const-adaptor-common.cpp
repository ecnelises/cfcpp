/* cf-test
purpose = "Compute common types with raw pointers and other const iterator specializations"
clauses = ["const.iterators.iterator","iterator.synopsis"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
using A = std::basic_const_iterator<int *>;
using B = std::basic_const_iterator<const int *>;
static_assert(std::same_as<std::common_type_t<A, const int *>, B>);
static_assert(std::same_as<std::common_type_t<int *, B>, B>);
static_assert(std::same_as<std::common_type_t<A, B>, B>);
int main() {
  int n = 42;
  A i(&n);
  B j = i;
  return *j;
}
