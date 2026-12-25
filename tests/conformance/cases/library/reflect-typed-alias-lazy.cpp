/* cf-test
purpose = "Forming an alias to a pending specialization leaves the target's body uninstantiated."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> struct Reject { static_assert(sizeof(T) > 8); };
template<class T> using Delayed = Reject<T>;
static_assert(can_substitute(^^Delayed, {^^int}));
constexpr auto alias = substitute(^^Delayed, {^^int});
static_assert(template_of(alias) == ^^Delayed);
int main() { return 42; }
