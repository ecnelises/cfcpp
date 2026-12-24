/* cf-test
purpose = "Respect constraints on a substituted class template"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T>
  requires(sizeof(T) > 1)
struct Large {};
static_assert(!can_substitute(^^Large, {^^char}));
static_assert(can_substitute(^^Large, {^^int}));
int main() { return 42; }
