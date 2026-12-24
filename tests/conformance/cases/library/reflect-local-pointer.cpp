/* cf-test
purpose = "Distinguish pointers to identically named local classes"
clauses = ["meta.reflection.queries", "expr.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval info g() {
  struct S {};
  return ^^const S *;
}
consteval info h() {
  struct S {};
  return ^^const S *;
}
static_assert(g() != h());
int main() { return 42; }
