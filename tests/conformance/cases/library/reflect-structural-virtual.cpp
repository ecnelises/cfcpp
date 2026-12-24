/* cf-test
purpose = "C++26 virtual base classes can have constexpr constructors"
clauses = ["meta.reflection.traits", "meta.unary.prop", "temp.param", "basic.types.general"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A {
  constexpr A() {}
  virtual void f() {}
};
struct B : virtual A {};
static_assert(std::is_structural_v<A>);
static_assert(std::is_structural_v<B>);
int main() { return 42; }
