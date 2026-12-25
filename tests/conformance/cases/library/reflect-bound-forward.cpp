/* cf-test
purpose = "An undeduced result prevents substitution until a definition is available."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "dcl.spec.auto", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> auto pending(T);
constexpr auto handle = ^^pending;
static_assert(!can_substitute(handle, {^^int}));
template<class U> auto pending(U n) { return n + 1; }
static_assert(can_substitute(handle, {^^int}));
constexpr auto r = substitute(handle, {^^int});
static_assert(template_of(r) == handle);
int main() { return [:r:](41); }
