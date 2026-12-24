/* cf-test
purpose = "Interleave functions, fields and aliases by declaration"
clauses = ["meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A {
  int i;
  void f() {};
  double d;
  using Name = int;
};
constexpr auto c = access_context::current();
static_assert(members_of(^^A, c)[0] == ^^A::i);
static_assert(members_of(^^A, c)[1] == ^^A::f);
static_assert(members_of(^^A, c)[2] == ^^A::d);
static_assert(members_of(^^A, c)[3] == ^^A::Name);
int main() { return 42; }
