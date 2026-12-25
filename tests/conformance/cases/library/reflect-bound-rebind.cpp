/* cf-test
purpose = "A function template handle survives its later definition and renamed parameters."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.over.link", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> int plus(T);
constexpr auto saved = ^^plus;
constexpr auto r = substitute(saved, {^^int});
template<class U> int plus(U value) { return value + 1; }
static_assert(saved == ^^plus);
static_assert(template_of(r) == saved);
static_assert(r == ^^plus<int>);
int main() { return [:r:](41); }
