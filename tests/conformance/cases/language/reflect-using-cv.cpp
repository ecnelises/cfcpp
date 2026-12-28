/* cf-test
purpose = "Use a type alias brought in by a using-declaration as part of a qualified type-id."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
using T = int;
}
using lib::T;
static_assert(^^const T == ^^const int);
int main() { return T(42); }
