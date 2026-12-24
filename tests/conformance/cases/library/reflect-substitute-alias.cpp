/* cf-test
purpose = "Preserve the identity of a substituted alias"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> using Ptr = T *;
static_assert(dealias(substitute(^^Ptr, {^^int})) == ^^int *);
static_assert(substitute(^^Ptr, {^^int}) == ^^Ptr<int>);
int main() { return 42; }
