/* cf-test
purpose = "Reflect an alias template-id with an introduced template name."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
template<class T> using X = T *;
}
using lib::X;
static_assert(dealias(^^X<int>) == ^^int *);
int main() { return 42; }
