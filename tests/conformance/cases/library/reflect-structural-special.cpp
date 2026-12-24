/* cf-test
purpose = "Check literal constructors and destructors on structural classes"
clauses = ["meta.reflection.traits", "meta.unary.prop", "temp.param", "basic.types.general"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct Nonliteral {
  Nonliteral(int);
  int x;
};
struct A {
  int x;
  ~A() {}
};
struct B {
  int x;
  constexpr ~B() {}
};
struct C {
  int x;
  constexpr C(int n) : x(n) {}
};
static_assert(!std::is_structural_v<Nonliteral>);
static_assert(!std::is_structural_v<A>);
static_assert(std::is_structural_v<B>);
static_assert(std::is_structural_v<C>);
static_assert(!is_structural_type(^^Nonliteral));
int main() { return 42; }
