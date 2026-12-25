/* cf-test
purpose = "Propagate the non-throwing iter_move and iter_swap operations of underlying pointers."
clauses = ["range.zip.iterator"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
int a[2], b[3];
using Z = decltype(std::views::zip(a, b));
using I = std::ranges::iterator_t<Z>;
static_assert(noexcept(std::ranges::iter_move(std::declval<const I &>())));
static_assert(noexcept(std::ranges::iter_swap(std::declval<const I &>(),
                                             std::declval<const I &>())));
