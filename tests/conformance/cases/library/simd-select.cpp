/* cf-test
purpose = "Select scalars, masks and vectors and retain scalar min and max after importing the vector overloads."
clauses = ["simd.alg", "simd.cond", "simd.mask.cond", "simd.mask.binary"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <algorithm>
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 5>;
using M = V::mask_type;
constexpr V x([](int i) { return i; });
constexpr M m = x < 2;
static_assert(s::select(m, 40, 32)[1] == 40);
static_assert(s::select(m, x, 5)[3] == 5);
static_assert(s::select(m, -1, x)[0] == -1);
static_assert(s::select(m, false, true).to_ullong() == 28);
static_assert(s::select(m, m, !m).to_ullong() == 31);
static_assert(s::all_of(std::min(x, V(2)) <= 2));
static_assert(s::all_of(std::max(x, V(3)) >= 3));
static_assert(std::minmax(x, V(2)).first[4] == 2);
static_assert(std::clamp(x, V(1), V(3))[4] == 3);
static_assert(std::min(2, 4) == 2);
int main() { return s::select(m, V(40), V(41))[1] + 2; }
