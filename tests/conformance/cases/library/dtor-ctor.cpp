/* cf-test
purpose = "Defaulted constructors propagate throwing member constructors and account for deleted and reference members."
clauses = ["meta.unary.prop","class.dtor","except.spec","class.default.ctor"]
mode = "constexpr"
*/
#include <type_traits>
#include <utility>
struct A {
  A() noexcept(false) {}
};
struct B {
  A a;
  B() = default;
};
struct C {
  int &n;
};
struct D {
  int n;
  D() = default;
};
struct E {
  D data[2];
};
static_assert(!std::is_nothrow_default_constructible_v<B>);
static_assert(!std::is_default_constructible_v<C>);
static_assert(std::is_nothrow_default_constructible_v<D>);
static_assert(std::is_trivially_default_constructible_v<E>);
