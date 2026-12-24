/* cf-test
purpose = "An unresolved placeholder result prevents substitution"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> auto f();
static_assert(!can_substitute(^^f, {^^int}));
int main() { return 42; }
