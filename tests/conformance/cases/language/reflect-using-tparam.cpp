/* cf-test
purpose = "Prefer a template parameter over the outer using-declaration."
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
template<class T> consteval bool ok() { return ^^T == ^^long; }
static_assert(ok<long>());
int main() { return T(42); }
