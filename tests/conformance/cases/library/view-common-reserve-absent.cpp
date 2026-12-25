/* cf-test
purpose = "The common view exposes a reserve hint only in C++26 for an approximately sized base."
clauses = ["range.common.overview", "range.common.view"]
mode = "constexpr"
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
struct R : std::ranges::view_base {
  int* begin();
  End end();
  unsigned size() const;
};
struct Unsized : std::ranges::view_base {
  int* begin();
  End end();
};
template<class T> concept Hint = requires(T& r) { r.reserve_hint(); };
static_assert(!Hint<std::ranges::common_view<Unsized>>);
#ifdef __cpp_lib_ranges_reserve_hint
static_assert(Hint<std::ranges::common_view<R>>);
#else
static_assert(!Hint<std::ranges::common_view<R>>);
#endif
