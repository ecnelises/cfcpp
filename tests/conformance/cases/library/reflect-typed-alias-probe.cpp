/* cf-test
purpose = "Failure to form an alias must leave a later valid reference substitution available."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> using Ref = T &;
static_assert(!can_substitute(^^Ref, {^^void}));
static_assert(can_substitute(^^Ref, {^^int}));
constexpr auto p = substitute(^^Ref, {^^int});
static_assert((p == ^^Ref<int>) && dealias(p) == ^^int &);
int main() { int n = 42; typename [:p:] ref = n; return ref; }
