/* cf-test
purpose = "A pointer with an object that is not a callable deleter does not form a viable shared pointer constructor."
clauses = ["util.smartptr.shared.const","meta.unary.prop"]
mode = "constexpr"
*/
#include <memory>
#include <type_traits>
struct NotCallable {};
using P = std::shared_ptr<int>;
static_assert(!std::is_constructible_v<P, int*, NotCallable>);
static_assert(!std::is_constructible_v<P, int*, NotCallable, std::allocator<int>>);
static_assert(std::is_constructible_v<P, int*, std::default_delete<int>>);
