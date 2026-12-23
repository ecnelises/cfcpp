/* cf-test
purpose = "Slicing can produce scalars as well as rank-two shapes with no elements."
clauses = ["mdspan.sub.extents"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr auto a = subextents(extents<int>{});
static_assert(a.rank() == 0);
constexpr auto b = subextents(extents<int, 2, 3>{}, 1, 2);
static_assert(b.rank() == 0);
constexpr auto c =
    subextents(extents<int, 0, 2, 3>{}, full_extent, pair{0, 0}, 2);
static_assert(c.rank() == 2 && c.rank_dynamic() == 1 && c.extent(0) == 0 &&
              c.extent(1) == 0);
int main() { return 42; }
