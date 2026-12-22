/* cf-test
purpose = "A virtual method alone does not make the destructor virtual or non-trivial."
clauses = ["meta.unary.prop","class.dtor","except.spec"]
mode = "constexpr"
*/
#include <type_traits>
#include <utility>
struct A {
  virtual int call();
};
struct B {
  virtual ~B() = default;
};
struct C : B {};
static_assert(std::is_trivially_destructible_v<A>);
static_assert(!std::has_virtual_destructor_v<A>);
static_assert(std::has_virtual_destructor_v<C>);
static_assert(!std::is_trivially_destructible_v<C>);
static_assert(std::is_nothrow_destructible_v<C>);
