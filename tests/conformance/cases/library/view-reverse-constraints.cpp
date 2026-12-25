/* cf-test
purpose = "Reject forward-only sources and admit empty bidirectional sources"
clauses = ["range.reverse.view", "range.reverse.overview"]
mode = "constexpr"
*/
#include <forward_list>
#include <ranges>
template<class T> concept reversible = requires(T& r) { r | std::views::reverse; };
static_assert(!reversible<std::forward_list<int>>);
static_assert(reversible<int[1]>);
constexpr auto empty = std::views::reverse(std::views::empty<int>);
static_assert(empty.begin() == empty.end() && empty.empty());
