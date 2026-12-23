/* cf-test
purpose = "Only the C++20 view and its iterator support the default empty state."
clauses = ["range.istream.iterator", "range.istream.view", "iterator.concept.winc"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <sstream>
using V = std::ranges::istream_view<int>;
using I = std::ranges::iterator_t<V>;
static_assert(std::ranges::input_range<V>);
int main() {
#if __cplusplus < 202302L
  V v;
  I i;
  return i == v.end() && v.begin() == v.end() ? 42 : 1;
#else
  static_assert(!std::default_initializable<V>);
  static_assert(!std::default_initializable<I>);
  return 42;
#endif
}
