/* cf-test
purpose = "Preserve cv conversions and reference types when accessing a reverse iterator"
clauses = ["reverse.iter.cons","reverse.iter.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
using A = std::reverse_iterator<int *>;
using B = std::reverse_iterator<const int *>;
static_assert(!std::constructible_from<A, B> && std::convertible_to<A, B>);
static_assert(std::same_as<decltype(std::declval<const A &>()[1]), int &>);
static_assert(std::same_as<std::iter_rvalue_reference_t<A>, int &&>);
static_assert(std::indirectly_swappable<A, A>);
int main() { return 42; }
