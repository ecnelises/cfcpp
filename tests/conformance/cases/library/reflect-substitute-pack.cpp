/* cf-test
purpose = "Bind empty and nonempty type packs"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class... Ts> struct X {};
static_assert(substitute(^^X, {^^int, ^^char, ^^bool}) == ^^X<int, char, bool>);
static_assert(substitute(^^X, {}) == ^^X<>);
int main() { return 42; }
