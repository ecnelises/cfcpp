/* cf-test
purpose = "Enumerate non-static data members in declaration order"
clauses = ["meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {
  int a;
  char b;
};
constexpr auto ctx = access_context::current();
static_assert(nonstatic_data_members_of(^^S, ctx)[0] == ^^S::a);
static_assert(nonstatic_data_members_of(^^S, ctx).size() == 2);
int main() { return 42; }
