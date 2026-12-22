/* cf-test
purpose = "A user-provided destructor with no explicit specification inherits a nonthrowing specification."
clauses = ["meta.unary.prop","class.dtor","except.spec"]
mode = "constexpr"
*/
#include <type_traits>
#include <utility>
struct T {
  ~T() {}
};
static_assert(std::is_nothrow_destructible_v<T>);
static_assert(noexcept(T{}));
static_assert(noexcept(std::declval<const T &>().~T()));
static_assert(!std::is_trivially_destructible_v<T>);
