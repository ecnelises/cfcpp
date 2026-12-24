/* cf-test
purpose = "Substitute a reflected type into a primary template"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct X {
  T v;
};
static_assert(can_substitute(^^X, {^^int}));
static_assert(substitute(^^X, {^^int}) == ^^X<int>);
int main() { return 42; }
