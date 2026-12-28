/* cf-test
purpose = "Reflect a function template-id with an introduced template name."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
template<class T> int f(T x) { return x; }
} // namespace lib
using lib::f;
static_assert(^^f<int> == ^^lib::f<int>);
int main() { return f(42); }
