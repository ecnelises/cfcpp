/* cf-test
purpose = "Substitute the reflected function template after a later declaration overloads its name."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "basic.lookup.general"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> constexpr int pick(T x) { return x + 1; }
constexpr auto chosen = ^^pick;
template<class T> constexpr int pick(T* x) { return *x - 1; }
static_assert(can_substitute(chosen, {^^int}));
constexpr auto r = substitute(chosen, {^^int});
static_assert(template_of(r) == chosen);
int main() { return [:r:](41); }
