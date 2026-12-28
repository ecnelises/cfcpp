/* cf-test
purpose = "Reflect a class template-id using an introduced template name."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
template<class T> struct X {
  T x;
};
} // namespace lib
using lib::X;
static_assert(^^X<int> == ^^lib::X<int>);
int main() { return X<int>{42}.x; }
