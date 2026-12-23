/* cf-test
purpose = "Recognize the four execution policies and remove cv and reference qualifiers only for dispatch."
clauses = ["execpol.type", "execpol.objects", "execpol.seq", "execpol.par", "execpol.parunseq", "execpol.unseq"]
mode = "run"
result = 42
*/
#include <execution>
#include <type_traits>
namespace ex = std::execution;
template <class P>
  requires std::is_execution_policy_v<std::remove_cvref_t<P>>
constexpr int id(P &&) {
  using T = std::remove_cvref_t<P>;
  if constexpr (std::is_same_v<T, ex::sequenced_policy>)
    return 1;
  if constexpr (std::is_same_v<T, ex::parallel_policy>)
    return 2;
  if constexpr (std::is_same_v<T, ex::parallel_unsequenced_policy>)
    return 4;
  return 8;
}
static_assert(std::is_execution_policy<ex::sequenced_policy>::value);
static_assert(!std::is_execution_policy_v<decltype(ex::seq)>);
static_assert(!std::is_execution_policy_v<ex::parallel_policy &>);
static_assert(!std::is_execution_policy_v<int>);
static_assert(id(ex::seq) == 1 && id(ex::par) == 2 && id(ex::par_unseq) == 4 &&
              id(ex::unseq) == 8);
int main() {
  auto copy = ex::par;
  return id(copy) + id(ex::unseq) * 5;
}
