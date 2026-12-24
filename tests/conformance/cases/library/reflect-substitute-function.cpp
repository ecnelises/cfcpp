/* cf-test
purpose = "Splice a substituted function after address selection"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> constexpr T inc(T a) { return a + 1; }
constexpr auto r = substitute(^^inc, {^^int});
static_assert(r == ^^inc<int>);
int main() { return [:r:](41); }
