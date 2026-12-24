/* cf-test
purpose = "Pass a template as a reflected argument"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct Box {};
template <template <class> class T> struct X {};
static_assert(substitute(^^X, {^^Box}) == ^^X<Box>);
int main() { return 42; }
