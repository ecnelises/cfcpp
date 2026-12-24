/* cf-test
purpose = "The parent of a local typedef is a function"
clauses = ["meta.reflection.scope", "meta.reflection.queries", "expr.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval bool check() {
  typedef int X;
  return is_type_alias(^^X) && parent_of(^^X) == current_function();
}
static_assert(check());
int main() { return 42; }
