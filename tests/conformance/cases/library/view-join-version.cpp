/* cf-test
purpose = "Permit prvalue non-view inner ranges starting with the C++23 draft."
clauses = ["range.join.overview", "range.join.view"]
mode = "constexpr"
*/
#include <ranges>
#include <array>
struct Row {
  std::array<int, 2> operator()(int i) const { return {i, i + 1}; }
};
template<class T> concept CanJoin = requires(T &r) { std::views::join(r); };
using Transformed = decltype(std::views::transform(std::declval<int (&)[2]>(), Row{}));
#if __cplusplus >= 202302L
static_assert(CanJoin<Transformed>);
#else
static_assert(!CanJoin<Transformed>);
#endif
