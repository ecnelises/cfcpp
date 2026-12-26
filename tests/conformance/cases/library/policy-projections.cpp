/* cf-test
purpose = "Deduce default policy predicates and projections from empty braces while comparing projected values."
clauses = ["algorithms.parallel.overloads", "alg.sort", "alg.equal", "alg.min.max", "alg.foreach"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_parallel_algorithm = 202506}
*/
#include <algorithm>
#include <execution>
#include <type_traits>
namespace r = std::ranges;
struct Row {
  int key;
};
struct Positive {
  bool operator()(int x) const { return x > 0; }
};
template <class R>
concept CanSort =
    requires(R &r) { std::ranges::sort(std::execution::seq, r, {}); };
template <class R>
concept MissingPredicate =
    requires(R &r) { std::ranges::find_if(std::execution::seq, r); };
static_assert(!CanSort<Row[3]> && CanSort<int[3]>);
static_assert(!MissingPredicate<int[3]>);
int main() {
  Row rows[]{{13}, {11}, {12}};
  int keys[]{11, 12, 13};
  auto p = std::execution::par;
  if (r::min(p, rows, {}, &Row::key).key != 11 ||
      r::max_element(p, rows, rows + 3, {}, &Row::key) != rows)
    return 1;
  if (r::partial_sort(p, rows, rows + 2, {}, &Row::key) != rows + 3 ||
      r::sort(p, rows, rows + 3, {}, &Row::key) != rows + 3)
    return 2;
  if (!r::equal(p, rows, keys, {}, &Row::key, {}) ||
      r::mismatch(p, keys, keys + 3, rows, rows + 3, {}, {}, &Row::key).in2 !=
          rows + 3)
    return 3;
  if (!r::all_of(p, keys, Positive{}, {}) ||
      r::adjacent_find(p, rows, {}, &Row::key) != rows + 3)
    return 4;
  auto add = [](int &x) { ++x; };
  if (r::for_each(p, keys, add, {}) != keys + 3 ||
      r::for_each_n(p, keys, 3, add, {}) != keys + 3)
    return 5;
  return keys[0] + keys[1] + keys[2];
}
