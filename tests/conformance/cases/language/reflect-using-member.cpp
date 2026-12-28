/* cf-test
purpose = "An overriding declaration hides its introduced base signature."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct A {
  int f() { return 0; }
};
struct B : A {
  using A::f;
  int f() { return 42; }
};
static_assert(^^B::f != ^^A::f);
int main() { return B{}.f(); }
