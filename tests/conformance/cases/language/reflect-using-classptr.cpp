/* cf-test
purpose = "A type introduced into a derived class can form the pointee of a reflected pointer type."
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
static_assert(^^B::X * == ^^A::X *);
int main() { return 42; }
