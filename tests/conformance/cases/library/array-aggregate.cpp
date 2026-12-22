/* cf-test
purpose = "Array is an aggregate whose remaining int elements are value initialized."
clauses = ["array.overview","dcl.init.aggr"]
mode = "constexpr"
*/
#include <array>
constexpr std::array<int, 4> a{40, 2};
static_assert(a.size() == 4 && a[0] + a[1] == 42 && a[2] == 0 && a[3] == 0);
