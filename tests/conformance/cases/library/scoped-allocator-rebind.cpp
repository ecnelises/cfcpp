/* cf-test
purpose = "Rebind the outer allocator while retaining each inner allocator."
clauses = ["allocator.adaptor","allocator.traits.types"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
using A = std::allocator<int>;
using S = std::scoped_allocator_adaptor<A, A>;
using R = std::allocator_traits<S>::rebind_alloc<long>;
static_assert(
    std::is_same_v<R, std::scoped_allocator_adaptor<std::allocator<long>, A>>);
int main() { return 42; }
