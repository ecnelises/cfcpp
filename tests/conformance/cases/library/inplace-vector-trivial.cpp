/* cf-test
purpose = "Propagate trivial operations separately from the nontrivial default constructor."
clauses = ["inplace.vector.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
using V = std::inplace_vector<int, 2>;
static_assert(std::is_trivially_copyable_v<V>);
static_assert(std::is_trivially_copy_constructible_v<V>);
static_assert(std::is_trivially_copy_assignable_v<V>);
static_assert(std::is_trivially_move_constructible_v<V>);
static_assert(std::is_trivially_move_assignable_v<V>);
static_assert(std::is_trivially_destructible_v<V>);
static_assert(std::is_nothrow_default_constructible_v<V>);
static_assert(!std::is_trivially_default_constructible_v<V>);
int main() { return 42; }
