/* cf-test
purpose = "Distinguish local classes with the same name in different functions"
clauses = ["meta.reflection.scope", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval info g() {
  struct S {};
  return ^^S;
}
consteval info h() {
  struct S {};
  return ^^S;
}
static_assert(g() != h());
static_assert(parent_of(g()) == ^^g);
static_assert(parent_of(h()) == ^^h);
int main() { return 42; }
