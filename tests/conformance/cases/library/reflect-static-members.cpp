/* cf-test
purpose = "Filter static data members without changing their order"
clauses = ["meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  static int a;
  int b;
  static int c;
};
static_assert(static_data_members_of(^^X, access_context::current())[1] ==
              ^^X::c);
int main() { return 42; }
