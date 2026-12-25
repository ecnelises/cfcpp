/* cf-test
purpose = "The declared arrow result changes from the outer iterator to the inner iterator."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "constexpr"
*/
#include <ranges>
using Rows = int[2][3];
using View = std::ranges::join_view<std::ranges::ref_view<Rows>>;
using Iterator = std::ranges::iterator_t<View>;
using Arrow = decltype(std::declval<const Iterator &>().operator->());
#if __cplusplus >= 202302L
static_assert(std::same_as<Arrow, int *>);
#else
static_assert(std::same_as<Arrow, int (*)[3]>);
#endif
