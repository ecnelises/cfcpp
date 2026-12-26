/* cf-test
purpose = "Use constexpr algorithms, allocator storage, comparisons and random sampling under their advertised versions."
clauses = ["version.syn", "alg.random.sample", "alg.sort", "allocator.members"]
mode = "run"
hosted = true
result = 42
*/
#include <algorithm>
#include <compare>
#include <memory>
#include <random>

static_assert(__cpp_lib_constexpr_dynamic_alloc >= 201907L);
static_assert(__cpp_lib_constexpr_algorithms >= 201806L);
static_assert(__cpp_lib_robust_nonmodifying_seq_ops >= 201304L);
static_assert(__cpp_lib_sample >= 201603L);
static_assert(__cpp_lib_three_way_comparison >= 201907L);
static_assert(std::compare_three_way{}(4, 2) > 0);
constexpr int compute() {
  std::allocator<int> alloc;
  int *p = alloc.allocate(3);
  for (int i = 0; i != 3; ++i)
    std::construct_at(p + i, 15 - i);
#if __cplusplus >= 202603L
  static_assert(__cpp_lib_constexpr_algorithms >= 202306L);
  std::stable_sort(p, p + 3);
#else
  std::sort(p, p + 3);
#endif
  int expected[] = {13, 14, 15};
  int result =
      std::equal(p, p + 3, expected, expected + 3) ? p[0] + p[1] + p[2] : 0;
  alloc.deallocate(p, 3);
  return result;
}
static_assert(compute() == 42);
int main() {
  int values[] = {1, 2, 3, 4};
  int sample[2]{};
  std::minstd_rand rng(7);
  auto end = std::sample(values, values + 4, sample, 2, rng);
  return end == sample + 2 && sample[0] < sample[1] ? compute() : 0;
}
