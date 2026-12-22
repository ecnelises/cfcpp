/* cf-test
purpose = "An explicit noexcept specification on a defaulted destructor overrides the implicit specification."
clauses = ["meta.unary.prop","class.dtor","except.spec"]
mode = "constexpr"
*/
#include <type_traits>
#include <utility>
struct T {
  ~T() noexcept(false) {}
};
struct A {
  T item;
  ~A() noexcept = default;
};
static_assert(std::is_nothrow_destructible_v<A>);
static_assert(noexcept(std::declval<A &>().~A()));
