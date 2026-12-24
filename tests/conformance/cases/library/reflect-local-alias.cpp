/* cf-test
purpose = "A block-scope type alias retains its identity"
clauses = ["meta.reflection.scope", "meta.reflection.queries", "expr.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int f() {
  using X = int;
  return is_type_alias(^^X) && dealias(^^X) == ^^int ? 42 : 0;
}
static_assert(f() == 42);
int main() { return 42; }
