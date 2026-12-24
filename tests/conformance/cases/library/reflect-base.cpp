/* cf-test
purpose = "Splice a direct base subobject"
clauses = ["meta.reflection.member.queries", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A {
  int x;
};
struct S : A {
  int y;
};
constexpr auto c = access_context::current();
constexpr auto b = bases_of(^^S, c)[0];
static_assert(type_of(b) == (^^A) && is_base(b));
static_assert(subobjects_of(^^S, c).size() == 2);
int main() {
  S s{{20}, 22};
  return s.[:b:].x + s.y;
}
