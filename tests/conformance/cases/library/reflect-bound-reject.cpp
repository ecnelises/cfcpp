/* cf-test
purpose = "A later overload must not rescue invalid arguments to the saved declaration."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.constr.atomic"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> requires (sizeof(T) == 1)
constexpr int select(T) { return 42; }
constexpr auto chosen = ^^select;
template<class T> constexpr int select(T*) { return 1; }
static_assert(!can_substitute(chosen, {^^int}));
constexpr auto r = substitute(chosen, {^^char});
int main() { return [:r:]('x'); }
