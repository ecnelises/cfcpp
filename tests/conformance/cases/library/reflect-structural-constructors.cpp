/* cf-test
purpose = "Account for constructor templates and inherited constructors"
clauses = ["meta.reflection.traits", "meta.unary.prop", "temp.param", "basic.types.general"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A {
  template <class T> constexpr A(T) {}
};
struct B {
  template <class T> B(T) {}
};
struct C : A {
  using A::A;
};
struct D {
  constexpr D(const D &) = default;
};
static_assert(std::is_structural_v<A>);
static_assert(!std::is_structural_v<B>);
static_assert(std::is_structural_v<C>);
static_assert(!std::is_structural_v<D>);
int main() { return 42; }
