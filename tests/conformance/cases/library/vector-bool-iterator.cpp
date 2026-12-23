/* cf-test
purpose = "Interoperate between mutable and constant random access iterators."
clauses = ["vector.bool","iterator.concept.random.access"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <iterator>
using V = std::vector<bool>;
static_assert(std::random_access_iterator<V::iterator>);
static_assert(std::random_access_iterator<V::const_iterator>);
static_assert(!std::contiguous_iterator<V::iterator>);
static_assert(std::is_same_v<std::iter_reference_t<V::iterator>, V::reference>);
int main() {
  V v{1, 0, 1};
  auto i = v.begin();
  V::const_iterator j = i;
  return i == j && j + 3 == v.end() && v.cend() - i == 3 ? 42 : 1;
}
