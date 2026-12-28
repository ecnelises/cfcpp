/* cf-test
purpose = "A nested type using-declaration adds no direct class member to members_of."
clauses = ["expr.reflect", "namespace.udecl", "meta.reflection.member.queries"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct A {
  struct X {};
};
struct B : A {
  using A::X;
  int n;
};
static_assert(members_of(^^B, access_context::unchecked()).size() == 7);
int main() { return B{{}, 42}.n; }
