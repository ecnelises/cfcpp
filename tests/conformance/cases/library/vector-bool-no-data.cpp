/* cf-test
purpose = "Expose a non-contiguous random access range with no data member."
clauses = ["vector.bool","iterator.concept.random.access"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <utility>
#include <ranges>
template <class T>
concept Data = requires(T &x) { x.data(); };
using V = std::vector<bool>;
static_assert(!Data<V>);
static_assert(std::ranges::random_access_range<V>);
static_assert(!std::ranges::contiguous_range<V>);
static_assert(std::is_same_v<decltype(std::declval<const V &>()[0]), bool>);
int main() { return 42; }
