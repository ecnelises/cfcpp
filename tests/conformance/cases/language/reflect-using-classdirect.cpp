/* cf-test
purpose = "Inherited type lookup without a using-declaration permits reflection."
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
struct B : A {};
static_assert(^^B::X == ^^A::X);
int main() { return 42; }
