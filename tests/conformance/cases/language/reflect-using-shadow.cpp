/* cf-test
purpose = "The dominating base declaration hides an introduction in a virtual base."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct A {
  struct X {};
};
struct B : virtual A {
  using A::X;
};
struct C : virtual B {
  struct X {};
};
struct D : virtual B, C {};
static_assert(^^D::X == ^^C::X);
int main() { return 42; }
