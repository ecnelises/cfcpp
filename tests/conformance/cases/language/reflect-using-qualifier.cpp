/* cf-test
purpose = "Use an introduced name as the qualifier of a different reflected member."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
struct A {
  struct X {};
};
} // namespace lib
using lib::A;
static_assert(^^A::X == ^^lib::A::X);
int main() { return 42; }
