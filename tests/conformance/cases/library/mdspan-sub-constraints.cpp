/* cf-test
purpose = "Constrain the slice count and pass only canonical index types to the layout."
clauses = ["mdspan.sub.map.sliceable", "mdspan.sub.sub"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
template <class M, class... S>
concept CanMap = requires(M m, S... s) { submdspan_mapping(m, s...); };
template <class M, class... S>
concept CanSlice = requires(M m, S... s) { submdspan(m, s...); };
using V = mdspan<int, extents<int, 10>>;
using M = V::mapping_type;
static_assert(!CanMap<M, short>);
static_assert(!CanMap<M, range_slice<int, int>>);
static_assert(!CanMap<M, pair<int, int>>);
static_assert(CanMap<M, extent_slice<int, int, int>>);
static_assert(!CanMap<M, int, int>);
static_assert(!CanSlice<V>);
static_assert(!CanSlice<V, int, int>);
static_assert(CanSlice<V, short>);
int main() { return 42; }
