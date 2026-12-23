/* cf-test
purpose = "Disallow a dangling data pointer but allow testing a temporary for emptiness"
clauses = ["range.prim.data","range.prim.empty"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <vector>
using V = std::vector<int>;
template <class T>
concept D = requires(T &&x) { std::ranges::data(static_cast<T &&>(x)); };
static_assert(!D<V> && D<V &>);
int main() { return std::ranges::empty(V{}) ? 42 : 0; }
