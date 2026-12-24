/* cf-test
purpose = "Construct masks from ordered generators, bits and bitsets and traverse immutable lanes."
clauses = ["simd.mask.overview", "simd.mask.ctor", "simd.mask.subscr", "simd.mask.comparison", "simd.mask.cassign", "simd.mask.reductions", "simd.iterator"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <iterator>
#include <simd>
namespace s = std::simd;
using M = s::mask<int, 5>;
static_assert(M::size == 5);
static_assert(std::is_trivially_copyable_v<M>);
static_assert(std::random_access_iterator<M::iterator>);
constexpr M m([](auto i) { return i % 2 == 0; });
static_assert(m.to_ullong() == 21);
static_assert(s::reduce_count(m) == 3);
static_assert((m == M(true)).to_ullong() == 21);
static_assert(s::reduce_max_index(!m) == 3);
constexpr bool test() {
  M a(61u);
  M b(a.to_bitset());
  b ^= M(true);
  if (b.to_ullong() != 2)
    return false;
  int n = 0;
  for (bool x : a)
    n += x;
  return n == 4 && (a.end() - a.begin()) == 5 && a.cbegin()[2];
}
static_assert(test());
int main() { return test() ? 42 : 1; }
