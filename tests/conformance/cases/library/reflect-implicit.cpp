/* cf-test
purpose = "Include implicitly declared special members"
clauses = ["meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int a;
};
static_assert(members_of(^^X, access_context::current()).size() == 7);
int main() { return 42; }
