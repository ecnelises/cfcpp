/* cf-test
purpose = "Erase iterators returned from a temporary container while preserving lvalue iterators"
clauses = ["range.dangling"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <vector>
using V = std::vector<int>;
static_assert(
    std::same_as<std::ranges::borrowed_iterator_t<V>, std::ranges::dangling>);
static_assert(std::same_as<std::ranges::borrowed_iterator_t<V &>, V::iterator>);
std::ranges::borrowed_iterator_t<V> f() {
  V v;
  return v.begin();
}
int main() {
  f();
  return 42;
}
