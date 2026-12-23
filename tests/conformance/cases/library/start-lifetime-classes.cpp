/* cf-test
purpose = "Check implicit-lifetime classes with deleted, trivial and user-provided special members."
clauses = ["meta.unary.prop","class.prop","basic.types.general"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_is_implicit_lifetime = 202302}
*/
#include <memory>
#include <new>
#include <type_traits>
struct A {
  int i;
};
struct B {
  B(int);
  B(const B &) = delete;
};
struct C {
  C(int);
};
struct D {
  ~D() {}
};
struct E {
  E() = delete;
  E(const E &) = delete;
};
struct F {
  ~F() = delete;
};
static_assert(std::is_implicit_lifetime_v<int>);
static_assert(std::is_implicit_lifetime_v<A>);
static_assert(!std::is_implicit_lifetime_v<B>);
static_assert(std::is_implicit_lifetime_v<const C>);
static_assert(!std::is_implicit_lifetime_v<D>);
static_assert(!std::is_implicit_lifetime_v<E>);
static_assert(std::is_implicit_lifetime_v<F>);
static_assert(std::is_implicit_lifetime_v<D[2]>);
int main() { return 42; }
