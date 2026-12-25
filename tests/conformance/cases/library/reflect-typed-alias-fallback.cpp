/* cf-test
purpose = "A constrained alias preserves its immediate substitution failure and its successful binding."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> requires (sizeof(T) > 1) using Checked = T *;
static_assert(!can_substitute(^^Checked, {^^char}));
constexpr auto p = substitute(^^Checked, {^^int});
static_assert(p == ^^Checked<int>);
int main() { int n = 42; typename [:p:] ptr = &n; return *ptr; }
