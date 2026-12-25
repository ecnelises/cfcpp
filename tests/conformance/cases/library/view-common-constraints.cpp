/* cf-test
purpose = "The class requires a non-common view even though the adaptor accepts a common input."
clauses = ["range.common.overview", "range.common.view"]
mode = "constexpr"
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
using V = std::ranges::subrange<int*, End>;
template<class T> concept Wrap = requires { typename std::ranges::common_view<T>; };
template<class T> concept Adapt = requires(T& t) { t | std::views::common; };
static_assert(Wrap<V> && Adapt<V>);
static_assert(!Wrap<int[2]> && Adapt<int[2]>);
static_assert(!Wrap<std::ranges::subrange<int*>>);
static_assert(!Wrap<int> && !Adapt<int>);
