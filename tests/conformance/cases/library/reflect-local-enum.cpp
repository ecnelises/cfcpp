/* cf-test
purpose = "Reflect the unqualified name and scope of a local enumeration"
clauses = ["meta.reflection.scope", "meta.reflection.queries", "expr.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval bool check() {
  enum class E { ok };
  return identifier_of(^^E) == "E" && parent_of(^^E) == current_function() &&
         !has_linkage(^^E);
}
static_assert(check());
int main() { return 42; }
