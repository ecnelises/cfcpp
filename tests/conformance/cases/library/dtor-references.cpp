/* cf-test
purpose = "Destruction of a reference does not depend on the destructor of the referent."
clauses = ["meta.unary.prop","class.dtor","except.spec"]
mode = "constexpr"
*/
#include <type_traits>
#include <utility>
struct T {
  ~T() = delete;
};
static_assert(std::is_nothrow_destructible_v<T &>);
static_assert(std::is_trivially_destructible_v<T &&>);
static_assert(!std::is_destructible_v<int[]>);
static_assert(!std::is_destructible_v<void>);
static_assert(!std::is_destructible_v<int()>);
