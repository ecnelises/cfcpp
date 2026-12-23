/* cf-test
purpose = "Preserve legacy category and rvalue references without claiming contiguity"
clauses = ["move.iterator","move.iter.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
using M = std::move_iterator<int *>;
using S = std::move_sentinel<const int *>;
static_assert(std::input_iterator<M>);
static_assert(std::sized_sentinel_for<S, M>);
static_assert(!std::contiguous_iterator<M>);
static_assert(std::same_as<M::reference, int &&>);
static_assert(std::same_as<std::iter_reference_t<M>, int &&>);
static_assert(std::same_as<typename std::iterator_traits<M>::iterator_category,
                           std::random_access_iterator_tag>);
int main() { return 42; }
