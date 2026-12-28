/* cf-test
purpose = "Reflect a variable template-id with an introduced template name."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
template<class> inline int x = 42;
}
using lib::x;
static_assert(^^x<int> == ^^lib::x<int>);
int main() { return x<int>; }
