/* cf-test
purpose = "Default construction of common_view follows default construction of the underlying view."
clauses = ["range.common.overview", "range.common.view"]
mode = "constexpr"
years = [23, 26]
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
struct V : std::ranges::view_base {
  V() = delete;
  V(int);
  int* begin();
  End end();
};
static_assert(std::ranges::view<V>);
static_assert(!std::default_initializable<std::ranges::common_view<V>>);
