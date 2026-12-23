/* cf-test
purpose = "Deduce a specialization using the exposition-only legacy input iterator."
clauses = ["range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
template <class T> struct C {
  T n;
  template <class I> C(I first, I last) : n(*first + last[-1]) {}
};
template <class I> C(I, I) -> C<typename std::iterator_traits<I>::value_type>;
int main() {
  int a[] = {20, 22};
  auto v = std::ranges::to<C>(a);
  static_assert(std::is_same_v<decltype(v), C<int>>);
  return v.n;
}
