/* cf-test
purpose = "An annotation belongs to a local alias declaration"
clauses = ["meta.reflection.scope", "meta.reflection.queries", "expr.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int check() {
  using T[[= 42]] = int;
  return extract<int>(annotations_of(^^T)[0]);
}
static_assert(check() == 42);
int main() { return 42; }
