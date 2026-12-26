/* cf-test
purpose = "Constrain policy calls by edition, range category, output capacity and iterator lifetime."
clauses = ["algorithms.parallel.overloads", "range.refinements", "range.dangling"]
mode = "run"
result = 42
years = [20, 23, 26]
reference_requires = {__cpp_lib_parallel_algorithm = 202506}
*/
#include <algorithm>
#include <array>
#include <execution>
#include <iterator>
#include <list>
#include <type_traits>
namespace r = std::ranges;
using Policy = std::execution::parallel_policy;
using Array = std::array<int, 3>;
struct End {
  int *p;
  friend bool operator==(int *i, End e) { return i == e.p; }
};
struct Sized {
  int *p;
  int *begin() { return p; }
  End end() { return {p + 3}; }
  unsigned size() { return 3; }
};
template <class P, class R>
concept Finds = requires(P p, R &r) { std::ranges::find(p, r, 1); };
template <class P, class R>
concept Orders = requires(P p, R &r) { std::ranges::sort(p, r); };
template <class S>
concept Searches =
    requires(Policy p, int *i, S last) { r::find(p, i, last, 1); };
template <class O>
concept Copies =
    requires(Policy p, int *i, O out) { r::copy(p, i, i, out, out); };
static_assert(!Finds<int, Array>);
static_assert(!Orders<Policy, std::list<int>>);
static_assert(!Finds<Policy, std::list<int>>);
static_assert(!Searches<End>);
static_assert(!Copies<std::back_insert_iterator<std::list<int>>>);
#if __cplusplus >= 202603L
static_assert(Finds<Policy, Array> && Orders<Policy, Array> && Copies<int *> &&
              Searches<int *>);
static_assert(r::sized_range<Sized> && !std::sized_sentinel_for<End, int *>);
static_assert(
    std::is_same_v<decltype(r::find(Policy{}, Array{}, 1)), r::dangling>);
static_assert(std::is_same_v<decltype(r::copy(Policy{}, Array{}, Array{})),
                             r::copy_result<r::dangling, r::dangling>>);
#else
static_assert(!Finds<Policy, Array> && !Orders<Policy, Array> &&
              !Copies<int *> && !Searches<int *>);
#endif
int main() {
  int a[]{40, 2, 0}, b[]{0, 0, 0};
#if __cplusplus >= 202603L
  Sized from{a}, to{b};
  auto res = r::copy(Policy{}, from, to);
#else
  auto res = r::copy(a, End{a + 3}, b);
#endif
  return res.in == a + 3 && res.out == b + 3 ? b[0] + b[1] : 1;
}
