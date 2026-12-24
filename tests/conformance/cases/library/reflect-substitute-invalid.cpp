/* cf-test
purpose = "Detect an invalid dependent alias without a hard error"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> using Element = typename T::element_type;
struct S {
  using element_type = int;
};
static_assert(can_substitute(^^Element, {^^S}));
static_assert(!can_substitute(^^Element, {^^int}));
int main() { return 42; }
