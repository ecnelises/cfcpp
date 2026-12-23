/* cf-test
purpose = "Expose the outer type and a self-referential innermost allocator."
clauses = ["allocator.adaptor.types"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
using A = std::allocator<int>;
using S = std::scoped_allocator_adaptor<A>;
static_assert(std::is_same_v<S::outer_allocator_type, A>);
static_assert(std::is_same_v<S::inner_allocator_type, S>);
int main() { return 42; }
