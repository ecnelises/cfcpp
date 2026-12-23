/* cf-test
purpose = "Keep legacy input category separate from the random access iterator concept"
clauses = ["range.iota.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
using I = r::iterator_t<r::iota_view<int, int>>;
static_assert(std::same_as<typename std::iterator_traits<I>::iterator_category,
                           std::input_iterator_tag>);
static_assert(std::random_access_iterator<I>);
static_assert(sizeof(std::iter_difference_t<I>) > sizeof(int));
int main() { return 42; }
