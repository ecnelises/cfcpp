/* cf-test
purpose = "Distinguish actual constant wrappers from lookalikes with absent or inconsistent conversions."
clauses = ["simd.ctor"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
struct Fake {
  static constexpr int value = 42;
};
struct Inconsistent {
  static constexpr int value = 999;
  constexpr operator int() const { return 42; }
};
struct Usable {
  static constexpr int value = 999;
  constexpr operator int() const { return 999; }
};
using V = std::simd::vec<signed char, 2>;
static_assert(!std::is_convertible_v<Fake, V>);
static_assert(std::is_convertible_v<Inconsistent, V>);
static_assert(!std::is_convertible_v<Usable, V>);
static_assert(std::is_convertible_v<std::integral_constant<int, 42>, V>);
static_assert(!std::is_convertible_v<std::integral_constant<int, 999>, V>);
constexpr V x(Inconsistent{});
int main() { return x[1]; }
