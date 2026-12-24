/* cf-test
purpose = "An unsatisfied requirement prevents function substitution"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T>
  requires requires { typename T::inner; }
int f();
static_assert(!can_substitute(^^f, {^^int}));
int main() { return 42; }
