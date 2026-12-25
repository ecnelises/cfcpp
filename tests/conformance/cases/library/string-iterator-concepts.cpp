/* cf-test
purpose = "String iterators model contiguous iteration and mixed sized sentinels with one-way const conversion."
clauses = ["string.iterators", "iterator.concept.contiguous"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <iterator>
int main() {
  using I = std::string::iterator;
  using CI = std::string::const_iterator;
  static_assert(std::contiguous_iterator<I> && std::contiguous_iterator<CI>);
  static_assert(std::same_as<std::iter_value_t<CI>, char>);
  static_assert(std::same_as<std::iter_reference_t<I>, char &>);
  static_assert(std::same_as<std::iter_reference_t<CI>, const char &>);
  static_assert(std::convertible_to<I, CI> && !std::convertible_to<CI, I>);
  static_assert(std::sized_sentinel_for<CI, I> && std::sized_sentinel_for<I, CI>);
  static_assert(std::totally_ordered_with<CI, I>);
  return 42;
}
