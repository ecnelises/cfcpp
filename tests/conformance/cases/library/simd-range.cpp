/* cf-test
purpose = "Deduce vectors from arrays, constrain fixed extents and zero the unselected inputs."
clauses = ["simd.ctor", "simd.flags.overview", "simd.subscr"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <array>
#include <simd>
#include <span>
#include <vector>
namespace s = std::simd;
constexpr int a[3] = {2, 3, 4};
constexpr s::basic_vec x(a);
static_assert(std::same_as<decltype(x), const s::vec<int, 3>>);
static_assert(x[0] == 2 && x[2] == 4);
constexpr std::array<short, 3> b = {10, 20, 30};
constexpr s::vec<int, 3> y(b);
static_assert(y[0] == 10);
static_assert(!std::is_constructible_v<s::vec<int, 3>, std::vector<int> &>);
static_assert(!std::is_constructible_v<s::vec<int, 3>, std::span<int>>);
constexpr s::vec<int, 3> z(std::span<const int, 3>(a), s::mask<int, 3>(5u));
static_assert(z[0] == 2 && z[1] == 0);
constexpr s::vec<float, 3> f(a, s::flag_convert);
int main() { return int(f[2]) + z[0] + y[2] + x[1] + x[1]; }
