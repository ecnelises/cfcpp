/* cf-test
purpose = "Invoke each generator once in ascending order, accepting only valid results for every index."
clauses = ["simd.ctor", "simd.mask.ctor"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 5>;
using M = V::mask_type;
struct Bad {
  template <int N>
    requires(N != 3)
  constexpr int operator()(std::integral_constant<int, N>) const {
    return N;
  }
};
struct Inexact {
  template <int N>
  constexpr auto operator()(std::integral_constant<int, N>) const {
    if constexpr (N == 4)
      return 3.5;
    else
      return N;
  }
};
static_assert(!std::is_constructible_v<V, Bad>);
static_assert(!std::is_constructible_v<V, Inexact>);
static_assert(!std::is_constructible_v<M, decltype([](int n) { return n; })>);
constexpr int f() {
  int i = 0;
  V v([&](auto k) { return i++ == k ? int(k) : -100; });
  M m([&](auto k) { return i++ == 5 + k; });
  return i + int(s::reduce(v, m)) + 22;
}
static_assert(f() == 42);
int main() { return f(); }
