/* cf-test
purpose = "Split exact widths into arrays, append a short tuple tail for a remainder and concatenate masks or vectors."
clauses = ["simd.creation", "simd.traits"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 7>;
constexpr V x([](int i) { return i + 1; });
constexpr auto a = s::chunk<3>(x);
static_assert(std::tuple_size_v<decltype(a)> == 3);
static_assert(std::get<1>(a)[1] == 5);
static_assert(std::get<2>(a)[0] == 7);
constexpr auto y = s::cat(std::get<0>(a), std::get<1>(a), std::get<2>(a));
static_assert(s::all_of(x == y));
constexpr auto b = s::chunk<s::vec<int, 2>>(s::cat(x, x));
static_assert(b.size() == 7 && b[5][0] == 4);
constexpr auto c = s::chunk<5>(x > 3);
static_assert(std::get<0>(c).to_ullong() == 24);
static_assert(std::get<1>(c).to_ullong() == 3);
static_assert(s::cat(std::get<1>(c), std::get<0>(c)).to_ullong() == 99);
constexpr auto z = s::chunk<20>(x);
static_assert(std::tuple_size_v<decltype(z)> == 1 && std::get<0>(z)[6] == 7);
int main() { return s::cat(x)[6] * 6; }
