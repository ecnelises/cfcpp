/* cf-test
purpose = "Reject missing, excess and non-type arguments"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct X {};
static_assert(!can_substitute(^^X, {}));
static_assert(!can_substitute(^^X, {^^int, ^^int}));
static_assert(!can_substitute(^^X, {reflect_constant(1)}));
int main() { return 42; }
