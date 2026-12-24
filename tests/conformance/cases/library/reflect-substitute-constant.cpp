/* cf-test
purpose = "A type cannot bind to an integer template parameter"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <int N> struct X {};
static_assert(!can_substitute(^^X, {^^int}));
static_assert(substitute(^^X, {reflect_constant(42)}) == ^^X<42>);
int main() { return 42; }
