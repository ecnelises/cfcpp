/* cf-test
purpose = "Reflect a new alias whose type was found through a using-declaration."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
struct A {
  int i;
};
} // namespace lib
using lib::A;
using B = A;
static_assert(dealias(^^B) == ^^lib::A);
int main() { return B{42}.i; }
