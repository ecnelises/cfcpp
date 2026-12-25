/* cf-test
purpose = "An unsized common view of distinct endpoints cannot acquire a size merely from the adaptor."
clauses = ["range.common.overview", "range.common.view"]
mode = "constexpr"
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
using V = std::ranges::subrange<int*, End>;
template<class T> concept HasSize = requires(const T& v) { v.size(); };
using C = std::ranges::common_view<V>;
static_assert(!HasSize<C>);
static_assert(!std::ranges::sized_range<const C>);
