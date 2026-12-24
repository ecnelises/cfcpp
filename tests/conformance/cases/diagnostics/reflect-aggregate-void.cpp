/* cf-test
purpose = "Void is not an object type for a generated member"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
consteval { // cf-fail
  define_aggregate(^^S, {data_member_spec(^^void, {.name = "x"})});
}
int main() { return 42; }
