/* cf-test
purpose = "Filter a nested private class declaration"
clauses = ["meta.reflection.access.queries", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A {};
struct B : A {
private:
  struct I;

public:
  int n;
};
static_assert(members_of(^^B, access_context::current()).size() == 7);
static_assert(members_of(^^B, access_context::unchecked()).size() == 8);
int main() { return 42; }
