/* cf-test
purpose = "Read a constant from a variable argument"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <int N> struct X {};
constexpr int answer = 42;
static_assert(substitute(^^X, {^^answer}) == ^^X<42>);
int main() { return 42; }
