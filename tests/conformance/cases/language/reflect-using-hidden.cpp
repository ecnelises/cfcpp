/* cf-test
purpose = "A derived class can hide an introduced type with a new type."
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
struct B : A {
  using A::X;
};
struct C : B {
  struct X {};
};
static_assert(^^C::X != ^^A::X);
int main() { return 42; }
