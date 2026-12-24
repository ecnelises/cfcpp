/* cf-test
purpose = "Substitute a reflection value into a template"
clauses = ["meta.reflection.substitute", "meta.reflection.result"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <auto I> struct X {};
static_assert(substitute(^^X, {reflect_constant(^^double)}) == ^^X<^^double>);
int main() { return 42; }
