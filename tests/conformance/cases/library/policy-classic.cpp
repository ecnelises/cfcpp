/* cf-test
purpose = "Dispatch classic algorithms with all four execution policies, including the void for_each result, distinct output iterators and stable ordering."
clauses = ["algorithms.parallel.overloads", "algorithms.parallel.exec", "alg.foreach", "alg.sort", "alg.merge"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <execution>
#include <type_traits>

static_assert(__cpp_lib_parallel_algorithm >= 201603L);
#if __cplusplus >= 202603L
static_assert(__cpp_lib_parallel_algorithm >= 202506L);
#endif

struct Row {
  int key;
  int id;
};
struct Use {
  void operator()(int &n) const { ++n; }
};
template <class P>
concept CanFind = requires(P p, int *x) { std::find(p, x, x, 1); };
static_assert(!CanFind<int>);
static_assert(CanFind<const std::execution::parallel_policy &>);
static_assert(
    std::is_same_v<decltype(std::for_each(std::execution::par, (int *)nullptr,
                                          (int *)nullptr, Use{})),
                   void>);

int main() {
  const auto p = std::execution::par;
  int a[]{4, 1, 2, 3};
  std::sort(p, a, a + 4);
  auto next = std::for_each_n(std::execution::par_unseq, a, 2, Use{});
  if (next != a + 2 || std::count(p, a, a + 4, 3) != 2)
    return 1;
  if (!std::all_of(std::execution::unseq, a, a + 4,
                   [](int x) { return x > 1; }))
    return 2;
  if (std::search_n(std::execution::seq, a, a + 4, 2, 3) != a + 1)
    return 3;
  int b[]{2, 4};
  int output[6]{};
  if (std::merge(p, a, a + 4, b, b + 2, output) != output + 6)
    return 4;
  int expected[]{2, 2, 3, 3, 4, 4};
  if (!std::equal(p, output, output + 6, expected, expected + 6))
    return 5;
  if (std::unique(p, output, output + 6) != output + 3)
    return 6;
  Row rows[]{{2, 0}, {1, 1}, {1, 2}};
  std::stable_sort(p, rows, rows + 3,
                   [](const Row &x, const Row &y) { return x.key < y.key; });
  if (rows[0].id != 1 || rows[1].id != 2)
    return 7;
  return 40 + *std::min_element(p, output, output + 3);
}
