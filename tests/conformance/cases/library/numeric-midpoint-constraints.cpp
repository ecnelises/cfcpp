/* cf-test
purpose = "Constrain pointer midpoints to object types and arithmetic midpoints to non-bool types."
clauses = ["numeric.ops.midpoint"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
template <class T>
concept Mid = requires(T t) { std::midpoint(t, t); };
static_assert(!Mid<bool> && !Mid<void *> && !Mid<void (*)()>);
static_assert(Mid<char> && Mid<const int *> && Mid<float>);
int main() { return 42; }
