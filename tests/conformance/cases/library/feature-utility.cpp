/* cf-test
purpose = "Use array, tuple, trait, iterator and utility facilities advertised by the corresponding feature macros."
clauses = ["version.syn", "array.creation", "tuple.elem", "meta.unary.cat"]
mode = "run"
result = 42
*/
#include <array>
#include <iterator>
#include <tuple>
#include <type_traits>
#include <utility>

static_assert(__cpp_lib_array_constexpr >= 201811L);
static_assert(__cpp_lib_to_array >= 201907L);
static_assert(__cpp_lib_bounded_array_traits >= 201902L);
static_assert(__cpp_lib_is_aggregate >= 201703L);
static_assert(__cpp_lib_transformation_trait_aliases >= 201304L);
static_assert(__cpp_lib_type_trait_variable_templates >= 201510L);
static_assert(__cpp_lib_constexpr_iterator >= 201811L);
static_assert(__cpp_lib_constexpr_tuple >= 201811L);
static_assert(__cpp_lib_constexpr_utility >= 201811L);
static_assert(__cpp_lib_tuples_by_type >= 201304L);
static_assert(std::is_bounded_array_v<int[2]> &&
              std::is_unbounded_array_v<long[]>);
static_assert(std::is_aggregate_v<std::array<int, 2>>);
static_assert(std::is_same_v<std::remove_extent_t<int[2]>, int>);

constexpr int calculate() {
  auto a = std::to_array({40, 1});
  std::tuple<long, int> t{0L, 0};
  std::get<long>(t) = std::exchange(a.front(), 1);
  std::get<int>(t) = *std::next(a.begin()) + a.front();
  std::pair<int, long> p{std::get<int>(t), std::get<long>(t)};
  return std::get<int>(p) + std::get<long>(p);
}
static_assert(calculate() == 42);
int main() { return calculate(); }
