/* cf-test
purpose = "Preserve distinct value, reference and rvalue tuple types on a contiguous base."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
#include <tuple>
int a[]{20, 22};
using V = decltype(std::views::enumerate(a));
using D = std::ranges::range_difference_t<V>;
using I = std::ranges::iterator_t<V>;
static_assert(std::ranges::borrowed_range<V> && std::ranges::random_access_range<V>);
static_assert(!std::ranges::contiguous_range<V>);
static_assert(std::same_as<typename std::iterator_traits<I>::iterator_category, std::input_iterator_tag>);
static_assert(std::same_as<std::ranges::range_value_t<V>, std::tuple<D, int>>);
static_assert(std::same_as<std::ranges::range_reference_t<V>, std::tuple<D, int&>>);
static_assert(std::same_as<std::ranges::range_rvalue_reference_t<V>, std::tuple<D, int&&>>);
